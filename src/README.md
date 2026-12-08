# Source Code

## `main.c`
Implementation of the main functionality of the application.

## `kernel.c` and `kernel.h`
These define the outputs, the default model parameters, and the `KernelParameters` struct
that the kernels read. They contain the helpers that both kernels share, and the kernel
entry points `calculateOutputUxHw()` and `calculateOutputMonteCarlo()`.

## `kernel-uxhw.c` and `kernel-uxhw.h`
The UxHw® kernel. It evaluates a single price path, with the UxHw API representing the
distribution of the stock price at maturity, to give the distribution of each option price.
It is adapted from the Armstrong book `MonteCarloPricer` code.

## `kernel-monte-carlo.c` and `kernel-monte-carlo.h`
The Monte Carlo kernel. It runs the same option pricing once per Monte Carlo path,
and is used for native Monte Carlo runs (`-M`).

## `BlackScholesModel.c`, `CallOption.c` and `PutOption.c`
Implementation of the Black-Scholes model price path and the call and put option payoffs.
Each file has a matching `.h` file.

## `utilities.c` and `utilities.h`
These contain utility methods for parsing, setting, and reporting
the usage of demo-specific command-line arguments of C/C++ demo applications.
These methods call similar methods from `common.c` for handling
command-line arguments common to all of our C/C++ demo applications.

## `common.c` and `common.h`
These contain utility methods for parsing, setting, and reporting
the usage of command-line arguments common to all of our C/C++ demo applications,
as well as other methods that we commonly use across our
C/C++ demo applications, e.g., standard methods for I/O handling. These
source files are symlinks to the original files contained in the repository
[Signaloid-Demo-CommonUtilityRoutines](https://github.com/signaloid/Signaloid-Demo-CommonUtilityRoutines)
which is included as a submodule in `submodules/common`.

## `uxhw.c` and `uxhw.h`
These contain methods that implement the probabilistic versions of the methods
in the UxHw API (e.g., `UxHwDoubleGaussDist`) and uses the GNU Scientific Library (GSL)
random number generators to achieve that. This allows building our C/C++ demo applications
natively (i.e., on conventional architectures) and running native Monte Carlo evaluations
of our C/C++ demo applications without modifying the source code.
These source files are symlinks to the original files and are contained in the repository
[Signaloid-Demo-UxHwCompatibilityForNativeExecution](https://github.com/signaloid/Signaloid-Demo-UxHwCompatibilityForNativeExecution)
which is included as a submodule in `submodules/compat`.

## `config.mk`
Signaloid cores use this file to identify the source codes they will use when
building the C/C++ demo application.

# To Build Natively on Non-Signaloid Platforms

From the repository root, run:
```
make local-build
```

This builds the executable `demo-native-mc`. See the top-level `README.md`
for the prerequisites on Linux and macOS.
