# Welcome to the Kyua project!

Kyua is a **testing framework** for infrastructure software, originally
designed to equip BSD-based operating systems with a test suite.  This
means that Kyua is lightweight and simple, and that Kyua integrates well
with various build systems and continuous integration frameworks.

Kyua features an **expressive test suite definition language**, a **safe
runtime engine** for test suites and a **powerful report generation
engine**.

Kyua is for **both developers *and* users**, from the developer applying a
simple fix to a library to the system administrator deploying a new release
on a production machine.

Kyua is **able to execute test programs written with a plethora of testing
libraries and languages**.  The library of choice is
[ATF](https://github.com/freebsd/atf/), for which Kyua was originally
designed, but simple, framework-less test programs and TAP-compliant test
programs can also be executed through Kyua.

Kyua is licensed with a combination of BSD 2-Clause and BSD 3-Clause licenses.
See [LICENSE][/LICENSE] for more details.

Portions of this were developed with sponsorship from Google, but this is
**not** a Google product.

## Installation

### Using Binary Packages

kyua should be installed via binary packages whenever possible.

kyua is available on the following operating systems (at least):

| OS Distribution   | Install Command               |
|-------------------|-------------------------------|
| FreeBSD 10.x-13.x | `pkg install kyua`            |
| FreeBSD 14.x      | `pkg install FreeBSD-tests`   |
| FreeBSD 15.x+     | `pkg install FreeBSD-kyua`    |
| macOS (Homebrew)  | `brew install kyua`           |
| macOS (MacPorts)  | `port install kyua`           |
| NetBSD (pkgsrc)   | `pkg_add kyua`                |
| OpenBSD           | `pkg_add kyua`                |

### Using Source

Instructions for building and installing Kyua from source can be found in
[INSTALL.md](/INSTALL.md).

### Supported Test Engines

| Test Engine  | Version Added | Status  | Known Issues                                                                                            |
|--------------|---------------|---------|---------------------------------------------------------------------------------------------------------|
| ATF          | 0.10          | Mature  | [Link](https://github.com/freebsd/kyua/issues?q=is%3Aissue+state%3Aopen+label%3Aatf-integration)        |
| GoogleTest   | 0.15.0        | Beta    | [Link](https://github.com/freebsd/kyua/issues?q=is%3Aissue+state%3Aopen+label%3Agoogletest-integration) |
| Plain        | 0.10          | Mature  | N/A                                                                                                     |
| pytest       | N/A           | Planned | [Link](https://github.com/freebsd/kyua/issues?q=is%3Aissue+state%3Aopen+label%3Apytest-integration)     |
| TAP          | 0.10          | Mature  | [Link](https://github.com/freebsd/kyua/issues?q=is%3Aissue+state%3Aopen+label%3Atap-integration)        |

## Contributing

Want to contribute?  Great!  But please first read the guidelines provided
in [CONTRIBUTING.md](CONTRIBUTING.md).

If you are curious about who made this project possible, you can check out
the [list of copyright holders](AUTHORS) and a list of
[individual contributors](CONTRIBUTORS).


## Support

Please use the mailing list, [freebsd-testing@FreeBSD.org], or file issues in
[this repo](../../issues).

*Homepage:* https://github.com/freebsd/kyua/
