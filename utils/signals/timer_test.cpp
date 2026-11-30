// Copyright 2010 The Kyua Authors.
// All rights reserved.
//
// Redistribution and use in source and binary forms, with or without
// modification, are permitted provided that the following conditions are
// met:
//
// * Redistributions of source code must retain the above copyright
//   notice, this list of conditions and the following disclaimer.
// * Redistributions in binary form must reproduce the above copyright
//   notice, this list of conditions and the following disclaimer in the
//   documentation and/or other materials provided with the distribution.
// * Neither the name of Google Inc. nor the names of its contributors
//   may be used to endorse or promote products derived from this software
//   without specific prior written permission.
//
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
// "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
// LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
// A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
// OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
// SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
// LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
// DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
// THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
// (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
// OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

#include "utils/signals/timer.hpp"

extern "C" {
#include <sys/time.h>

#include <signal.h>
#include <unistd.h>
}

#include <atf-c++.hpp>
#include <cerrno>
#include <cstddef>
#include <iostream>
#include <memory>
#include <vector>

#include "utils/datetime.hpp"
#include "utils/defs.hpp"
#include "utils/format/containers.ipp"
#include "utils/format/macros.hpp"
#include "utils/signals/interrupts.hpp"
#include "utils/signals/programmer.hpp"

namespace datetime = utils::datetime;
namespace signals = utils::signals;

namespace {

/// A timer that inserts an element into a vector on activation.
class delayed_inserter : public signals::timer {
    /// Vector into which to insert the element.
    std::vector<int>& _destination;

    /// Element to insert into _destination on activation.
    const int _item;

    /// Timer activation callback.
    void callback(void)
    {
        signals::interrupts_inhibiter inhibiter;
        _destination.push_back(_item);
    }

public:
    /// Constructor.
    ///
    /// \param delta Time to the timer activation.
    /// \param destination Vector into which to insert the element.
    /// \param item Element to insert into destination on activation.
    delayed_inserter(const datetime::delta& delta,
                     std::vector<int>& destination, const int item) :
        signals::timer(delta),
        _destination(destination),
        _item(item)
    {
    }

    /// Constructor with an absolute deadline.
    ///
    /// \param when Absolute monotonic time of the activation.
    /// \param destination Vector into which to insert the element.
    /// \param item Element to insert into destination on activation.
    delayed_inserter(const datetime::monotonic_timestamp& when,
                     std::vector<int>& destination, const int item) :
        signals::timer(when),
        _destination(destination),
        _item(item)
    {
    }
};

/// Signal handler that does nothing.
static void
null_handler(const int /* signo */)
{
}

static volatile sig_atomic_t alarm_received = 0;

/// Records delivery to the handler installed before Kyua's timer.
static void
record_alarm(const int /* signo */)
{
    alarm_received = 1;
}

/// Waits for the activation of all given timers.
///
/// \param timers Pointers to all the timers to wait for.
static void
wait_timers(const std::vector<std::unique_ptr<signals::timer>>& timers)
{
    std::size_t n_fired, old_n_fired = 0;
    do {
        n_fired = 0;
        for (const auto& timer : timers) {
            if (timer->fired())
                ++n_fired;
        }
        if (old_n_fired < n_fired) {
            std::cout << "Waiting; " << n_fired << " timers fired so far\n";
            old_n_fired = n_fired;
        }
        ::usleep(100);
    } while (n_fired < timers.size());
}

} // anonymous namespace

ATF_TEST_CASE(program_seconds);
ATF_TEST_CASE_HEAD(program_seconds)
{
    set_md_var("timeout", "10");
}
ATF_TEST_CASE_BODY(program_seconds)
{
    signals::timer timer(datetime::delta(1, 0));
    ATF_REQUIRE(!timer.fired());
    while (!timer.fired())
        ::usleep(1000);
}

ATF_TEST_CASE(program_useconds);
ATF_TEST_CASE_HEAD(program_useconds)
{
    set_md_var("timeout", "10");
}
ATF_TEST_CASE_BODY(program_useconds)
{
    signals::timer timer(datetime::delta(0, 500000));
    ATF_REQUIRE(!timer.fired());
    while (!timer.fired())
        ::usleep(1000);
}

ATF_TEST_CASE(multiprogram_ordered);
ATF_TEST_CASE_HEAD(multiprogram_ordered)
{
    set_md_var("timeout", "20");
}
ATF_TEST_CASE_BODY(multiprogram_ordered)
{
    static const std::size_t n_timers = 100;

    std::vector<int> items, exp_items;
    std::vector<std::unique_ptr<signals::timer>> timers;

    const int initial_delay_ms = 1000000;
    for (std::size_t i = 0; i < n_timers; ++i) {
        exp_items.push_back(i);

        timers.push_back(std::make_unique<delayed_inserter>(
            datetime::delta(0, initial_delay_ms + (i + 1) * 10000), items, i));
        ATF_REQUIRE(!timers[i]->fired());
    }

    wait_timers(timers);
    for (const auto& timer : timers)
        timer->unprogram();

    ATF_REQUIRE_EQ(exp_items, items);
}

ATF_TEST_CASE(multiprogram_reorder_next_activations);
ATF_TEST_CASE_HEAD(multiprogram_reorder_next_activations)
{
    set_md_var("timeout", "20");
}
ATF_TEST_CASE_BODY(multiprogram_reorder_next_activations)
{
    std::vector<int> items;
    std::vector<std::unique_ptr<signals::timer>> timers;

    {
        // Register the whole group before any callback can run.
        signals::interrupts_inhibiter inhibiter;

        // First timer with an activation in the future.
        const datetime::delta initial_delay(0, 100000);
        timers.push_back(std::make_unique<delayed_inserter>(initial_delay,
                                                            items, 1));
        ATF_REQUIRE(!timers[timers.size() - 1]->fired());

        // Use the first timer's time origin so registration delays cannot
        // change the order of the deadlines.
        const datetime::monotonic_timestamp base =
            datetime::monotonic_timestamp::from_microseconds(
                timers[0]->when().to_microseconds() -
                initial_delay.to_microseconds());

        // Timer with an activation earlier than the previous one.
        timers.push_back(std::make_unique<delayed_inserter>(
            base + datetime::delta(0, 50000), items, 2));
        ATF_REQUIRE(!timers[timers.size() - 1]->fired());

        // Timer with an activation later than all others.
        timers.push_back(std::make_unique<delayed_inserter>(
            base + datetime::delta(0, 200000), items, 3));
        ATF_REQUIRE(!timers[timers.size() - 1]->fired());

        // Timer with an activation in between.
        timers.push_back(std::make_unique<delayed_inserter>(
            base + datetime::delta(0, 150000), items, 4));
        ATF_REQUIRE(!timers[timers.size() - 1]->fired());
    }

    wait_timers(timers);
    for (const auto& timer : timers)
        timer->unprogram();

    std::vector<int> exp_items;
    exp_items.push_back(2);
    exp_items.push_back(1);
    exp_items.push_back(4);
    exp_items.push_back(3);
    ATF_REQUIRE_EQ(exp_items, items);
}

ATF_TEST_CASE(multiprogram_and_cancel_some);
ATF_TEST_CASE_HEAD(multiprogram_and_cancel_some)
{
    set_md_var("timeout", "20");
}
ATF_TEST_CASE_BODY(multiprogram_and_cancel_some)
{
    std::vector<int> items;
    std::vector<std::unique_ptr<signals::timer>> timers;

    // First timer with an activation in the future.
    timers.push_back(std::make_unique<delayed_inserter>(datetime::delta(0,
                                                                        100000),
                                                        items, 1));

    // Timer with an activation earlier than the previous one.
    timers.push_back(std::make_unique<delayed_inserter>(datetime::delta(0,
                                                                        50000),
                                                        items, 2));

    // Timer with an activation later than all others.
    timers.push_back(std::make_unique<delayed_inserter>(datetime::delta(0,
                                                                        200000),
                                                        items, 3));

    // Timer with an activation in between.
    timers.push_back(std::make_unique<delayed_inserter>(datetime::delta(0,
                                                                        150000),
                                                        items, 4));

    // Cancel the first timer to reprogram next activation.
    timers[1]->unprogram();
    timers.erase(timers.begin() + 1);

    // Cancel another timer without reprogramming next activation.
    timers[2]->unprogram();
    timers.erase(timers.begin() + 2);

    wait_timers(timers);
    for (const auto& timer : timers)
        timer->unprogram();

    std::vector<int> exp_items;
    exp_items.push_back(1);
    exp_items.push_back(3);
    ATF_REQUIRE_EQ(exp_items, items);
}

ATF_TEST_CASE(multiprogram_and_expire_before_activations);
ATF_TEST_CASE_HEAD(multiprogram_and_expire_before_activations)
{
    set_md_var("timeout", "20");
}
ATF_TEST_CASE_BODY(multiprogram_and_expire_before_activations)
{
    std::vector<int> items;
    std::vector<std::unique_ptr<signals::timer>> timers;

    {
        signals::interrupts_inhibiter inhibiter;

        // First timer with an activation in the future.
        const datetime::delta initial_delay(0, 100000);
        timers.push_back(std::make_unique<delayed_inserter>(initial_delay,
                                                            items, 1));
        ATF_REQUIRE(!timers[timers.size() - 1]->fired());

        const datetime::monotonic_timestamp base =
            datetime::monotonic_timestamp::from_microseconds(
                timers[0]->when().to_microseconds() -
                initial_delay.to_microseconds());

        // Timer with an activation earlier than the previous one.
        timers.push_back(std::make_unique<delayed_inserter>(
            base + datetime::delta(0, 50000), items, 2));
        ATF_REQUIRE(!timers[timers.size() - 1]->fired());

        ::sleep(1);

        // Timer with an activation later than all others.
        timers.push_back(std::make_unique<delayed_inserter>(
            datetime::delta(0, 200000), items, 3));

        ::sleep(1);
    }

    wait_timers(timers);
    for (const auto& timer : timers)
        timer->unprogram();

    std::vector<int> exp_items;
    exp_items.push_back(2);
    exp_items.push_back(1);
    exp_items.push_back(3);
    ATF_REQUIRE_EQ(exp_items, items);
}

ATF_TEST_CASE(expire_before_firing);
ATF_TEST_CASE_HEAD(expire_before_firing)
{
    set_md_var("timeout", "20");
}
ATF_TEST_CASE_BODY(expire_before_firing)
{
    std::vector<int> items;

    {
        signals::interrupts_inhibiter inhibiter;

        auto timer = std::make_unique<delayed_inserter>(datetime::delta(0,
                                                                        1000),
                                                        items, 1234);
        ::sleep(1);
        // SIGALRM is blocked, so unprogram() must invoke the expired
        // timer's callback synchronously.
        timer->unprogram();
    }

    std::vector<int> exp_items;
    exp_items.push_back(1234);
    ATF_REQUIRE_EQ(exp_items, items);
}

ATF_TEST_CASE(reprogram_from_scratch);
ATF_TEST_CASE_HEAD(reprogram_from_scratch)
{
    set_md_var("timeout", "20");
}
ATF_TEST_CASE_BODY(reprogram_from_scratch)
{
    std::vector<int> items;

    {
        auto timer1 = std::make_unique<delayed_inserter>(
            datetime::delta(0, 100000), items, 1);
        timer1->unprogram();
    }

    // All constructed timers are now dead, so the interval timer should have
    // been reprogrammed.  Let's start over.
    {
        auto timer2 = std::make_unique<delayed_inserter>(
            datetime::delta(0, 200000), items, 2);
        while (!timer2->fired())
            ::usleep(1000);
        timer2->unprogram();
    }

    std::vector<int> exp_items;
    exp_items.push_back(2);
    ATF_REQUIRE_EQ(exp_items, items);
}

ATF_TEST_CASE(short_timer_fires);
ATF_TEST_CASE_HEAD(short_timer_fires)
{
    set_md_var("descr", "A short timer fires through normal signal delivery");
    set_md_var("timeout", "10");
}
ATF_TEST_CASE_BODY(short_timer_fires)
{
    // Block SIGALRM before programming the timer so we do not miss the
    // signal if the timer expires before we enter sigsuspend().
    signals::interrupts_inhibiter inhibiter;
    signals::timer timer(datetime::delta(0, 1));

    sigset_t wait_mask;
    sigfillset(&wait_mask);
    sigdelset(&wait_mask, SIGALRM);

    ATF_REQUIRE_ERRNO(EINTR, sigsuspend(&wait_mask) == -1);

    // Check that the signal handler fired the timer.  unprogram() can
    // fire an expired timer synchronously.
    ATF_REQUIRE(timer.fired());
    timer.unprogram();
}

ATF_TEST_CASE(unprogram);
ATF_TEST_CASE_HEAD(unprogram)
{
    set_md_var("timeout", "10");
}
ATF_TEST_CASE_BODY(unprogram)
{
    signals::timer timer(datetime::delta(0, 500000));
    timer.unprogram();
    usleep(500000);
    ATF_REQUIRE(!timer.fired());
}

ATF_TEST_CASE(unprogram_discards_pending_sigalrm);
ATF_TEST_CASE_HEAD(unprogram_discards_pending_sigalrm)
{
    set_md_var("descr",
               "Unprogramming the last timer discards any pending SIGALRMs");
    set_md_var("timeout", "10");
}
ATF_TEST_CASE_BODY(unprogram_discards_pending_sigalrm)
{
    signals::programmer sigalrm(SIGALRM, null_handler);
    {
        signals::interrupts_inhibiter inhibiter;

        // Set the timer beyond the test's timeout and raise SIGALRM
        // explicitly to make it pending without relying on timer expiration.
        signals::timer timer(datetime::delta(60, 0));
        ATF_REQUIRE_EQ(0, raise(SIGALRM));

        sigset_t pending;
        ATF_REQUIRE_EQ(0, sigpending(&pending));
        ATF_REQUIRE_EQ(1, sigismember(&pending, SIGALRM));

        timer.unprogram();

        ATF_REQUIRE(!timer.fired());
        ATF_REQUIRE_EQ(0, sigpending(&pending));
        ATF_REQUIRE_EQ(0, sigismember(&pending, SIGALRM));
    }

    sigalrm.unprogram();
}

ATF_TEST_CASE(unprogram_restores_itimer_real);
ATF_TEST_CASE_HEAD(unprogram_restores_itimer_real)
{
    set_md_var("descr",
               "The previous ITIMER_REAL resumes and signals its handler");
    set_md_var("timeout", "10");
}
ATF_TEST_CASE_BODY(unprogram_restores_itimer_real)
{
    signals::interrupts_inhibiter inhibiter;
    signals::programmer sigalrm(SIGALRM, record_alarm);
    // Keep the second expiration beyond the test timeout so it cannot mask
    // the loss of the first alarm.
    struct itimerval previous = {};
    previous.it_interval.tv_sec = 60;
    previous.it_value.tv_sec = 1;
    ATF_REQUIRE_EQ(0, setitimer(ITIMER_REAL, &previous, NULL));

    signals::timer timer(datetime::delta(60, 0));
    timer.unprogram();

    struct itimerval restored;
    ATF_REQUIRE_EQ(0, getitimer(ITIMER_REAL, &restored));
    ATF_REQUIRE_EQ(previous.it_interval.tv_sec, restored.it_interval.tv_sec);
    ATF_REQUIRE_EQ(previous.it_interval.tv_usec, restored.it_interval.tv_usec);
    ATF_REQUIRE(restored.it_value.tv_sec > 0 || restored.it_value.tv_usec > 0);

    // Atomically unblock SIGALRM even if the restored alarm is already pending.
    sigset_t wait_mask;
    sigfillset(&wait_mask);
    sigdelset(&wait_mask, SIGALRM);
    ATF_REQUIRE(!alarm_received);
    ATF_REQUIRE_ERRNO(EINTR, sigsuspend(&wait_mask) == -1);
    ATF_REQUIRE(alarm_received);

    const struct itimerval disabled = {};
    ATF_REQUIRE_EQ(0, setitimer(ITIMER_REAL, &disabled, NULL));
    sigalrm.unprogram();
}

ATF_TEST_CASE(unprogram_restores_sigalrm_handler);
ATF_TEST_CASE_HEAD(unprogram_restores_sigalrm_handler)
{
    set_md_var("descr",
               "Unprogramming the last timer restores the previous "
               "SIGALRM handler");
    set_md_var("timeout", "10");
}
ATF_TEST_CASE_BODY(unprogram_restores_sigalrm_handler)
{
    signals::programmer sigalrm(SIGALRM, null_handler);

    // Set the deadline beyond the test's timeout so we can inspect the
    // SIGALRM handler before the timer expires.
    signals::timer timer(datetime::delta(60, 0));
    struct sigaction action;
    ATF_REQUIRE_EQ(0, sigaction(SIGALRM, NULL, &action));
    ATF_REQUIRE(action.sa_handler != null_handler);

    timer.unprogram();

    ATF_REQUIRE_EQ(0, sigaction(SIGALRM, NULL, &action));
    ATF_REQUIRE_EQ(null_handler, action.sa_handler);
    sigalrm.unprogram();
}

ATF_TEST_CASE(calendar_backward);
ATF_TEST_CASE_HEAD(calendar_backward)
{
    set_md_var("timeout", "10");
}
ATF_TEST_CASE_BODY(calendar_backward)
{
    std::unique_ptr<signals::timer> timer;
    {
        // Ensure the calendar jump happens before any alarm is processed.
        signals::interrupts_inhibiter inhibiter;
        datetime::set_mock_now(
            datetime::timestamp::from_microseconds(2000000000));
        timer = std::make_unique<signals::timer>(datetime::delta(0, 100000));
        datetime::set_mock_now(
            datetime::timestamp::from_microseconds(1000000000));
    }

    // Moving calendar time backwards must not prevent the alarm from firing.
    while (!timer->fired())
        ::usleep(1000);
}

ATF_TEST_CASE(calendar_forward);
ATF_TEST_CASE_HEAD(calendar_forward)
{
    set_md_var("timeout", "10");
}
ATF_TEST_CASE_BODY(calendar_forward)
{
    datetime::set_mock_now(datetime::timestamp::from_microseconds(1000000000));
    // The deadline is beyond the test's timeout, so it cannot expire normally.
    signals::timer timer(datetime::delta(60, 0));
    datetime::set_mock_now(datetime::timestamp::from_microseconds(9000000000));

    // Processing an alarm must not treat the calendar jump as elapsed time.
    raise(SIGALRM);
    ATF_REQUIRE(!timer.fired());
}

ATF_INIT_TEST_CASES(tcs)
{
    ATF_ADD_TEST_CASE(tcs, calendar_backward);
    ATF_ADD_TEST_CASE(tcs, calendar_forward);
    ATF_ADD_TEST_CASE(tcs, program_seconds);
    ATF_ADD_TEST_CASE(tcs, program_useconds);
    ATF_ADD_TEST_CASE(tcs, multiprogram_ordered);
    ATF_ADD_TEST_CASE(tcs, multiprogram_reorder_next_activations);
    ATF_ADD_TEST_CASE(tcs, multiprogram_and_cancel_some);
    ATF_ADD_TEST_CASE(tcs, multiprogram_and_expire_before_activations);
    ATF_ADD_TEST_CASE(tcs, expire_before_firing);
    ATF_ADD_TEST_CASE(tcs, reprogram_from_scratch);
    ATF_ADD_TEST_CASE(tcs, short_timer_fires);
    ATF_ADD_TEST_CASE(tcs, unprogram);
    ATF_ADD_TEST_CASE(tcs, unprogram_discards_pending_sigalrm);
    ATF_ADD_TEST_CASE(tcs, unprogram_restores_itimer_real);
    ATF_ADD_TEST_CASE(tcs, unprogram_restores_sigalrm_handler);
}
