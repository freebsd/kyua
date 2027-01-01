# Testing Guidelines

## General principles

- Make the conditions required by the test explicit ([`unprogram_discards_pending_sigalrm`](../utils/signals/timer_test.cpp#L422-L444)).
- Use mutation testing to check whether a test detects the intended failure ([#309](https://github.com/freebsd/kyua/issues/309#issuecomment-6663032451)).
- Keep the arrange, act, and assert phases distinct ([`calendar_forward`](../utils/signals/timer_test.cpp#L541-L551)).

## Writing reliable time-dependent tests

Assume the scheduler can pause a test between any two instructions while clocks advance and other processes keep running. Would the assertions still hold if the pause lasted longer than the shortest timer interval?

### Measuring time and choosing deadlines

- Measure elapsed time with `datetime::monotonic_timestamp`. Use `datetime::set_mock_now()` to simulate calendar clock changes ([`do_elapsed_time_test()`](../utils/process/executor_test.cpp#L888-L910)).
- Derive duration bounds from the operation itself ([`do_elapsed_time_test()`](../utils/process/executor_test.cpp#L878-L919)).
- Compute related timers' absolute deadlines from a common time origin ([`multiprogram_reorder_next_activations`](../utils/signals/timer_test.cpp#L184-L209)).
- If a timer must remain active until cancellation, set its deadline beyond the test case timeout ([`unprogram_discards_pending_sigalrm`](../utils/signals/timer_test.cpp#L415-L435)).

### Waiting for events

- Wait for an observable condition and use the test case timeout to bound the wait ([`wait_timers()`](../utils/signals/timer_test.cpp#L96-L112)).
- Trigger events explicitly when their timing is irrelevant ([`unprogram_discards_pending_sigalrm`](../utils/signals/timer_test.cpp#L428-L441)).

### Controlling signal delivery

- Block signals before preparing state that a handler can observe ([`multiprogram_reorder_next_activations`](../utils/signals/timer_test.cpp#L174-L211)).
- Block the signal before arming the timer and use `sigsuspend()` to unblock it atomically while waiting ([`short_timer_fires`](../utils/signals/timer_test.cpp#L383-L394)).
- Verify signal delivery before cleanup can trigger the callback itself ([`short_timer_fires`](../utils/signals/timer_test.cpp#L396-L399)).

## Synchronizing concurrent processes

Use an explicit readiness signal whenever one process depends on another completing a step ([`do_elapsed_time_test()`](../utils/process/executor_test.cpp#L892-L907)).

## Reproducing timing failures

Inject delays or block signals to reproduce suspected race conditions. Determine whether the defect lies in the test or the implementation, then repeat the same experiment after the fix ([#309](https://github.com/freebsd/kyua/issues/309#issuecomment-6663032451)).

## Test isolation

## Resource cleanup

## Platform independence

## Signal safety

## Filesystem-dependent tests
