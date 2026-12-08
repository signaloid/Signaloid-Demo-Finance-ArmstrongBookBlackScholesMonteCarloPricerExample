[<img src="https://assets.signaloid.io/add-to-signaloid-cloud-logo-dark-latest.png#gh-dark-mode-only" alt="[Add to signaloid.io]" height="30">](https://signaloid.io/repositories?connect=https://github.com/signaloid/Signaloid-Demo-Finance-ArmstrongBookBlackScholesMonteCarloPricerExample#gh-dark-mode-only)
[<img src="https://assets.signaloid.io/add-to-signaloid-cloud-logo-light-latest.png#gh-light-mode-only" alt="[Add to signaloid.io]" height="30">](https://signaloid.io/repositories?connect=https://github.com/signaloid/Signaloid-Demo-Finance-ArmstrongBookBlackScholesMonteCarloPricerExample#gh-light-mode-only)

# Armstrong Book Black-Scholes Monte Carlo Pricer Application Use Case
Example demonstrating the Black-Scholes formula for the dynamics of a financial market. The application can calculate both the call option and the put option price.
The implementation of the model is based on https://johnarmstrongmaths.com/cppbook/chapter9/browse/FMLib9/index.html.

## Introduction
The Black-Scholes formula gives a theoretical estimate of the price of call and put options.
Call and put Options are calculated using the following formulas:
```math
\mathrm{C} = N (d_1) S_t - N (d_2) K e^{-r t }
```
```math
\mathrm{P} = N (-d_2) K e^{-r t } - N (-d_1) S_t 
```
```math
\text{where } d_1 = \frac{ln{\frac{S_t}{K} + (r + \frac{\sigma^2}{2}) t}}{\sigma\sqrt{t}}
```
```math
\text{and } d_2 = d_1 - \sigma\sqrt{t}
```
where:

$C$ = Call option price

$P$ = Put option price

$N$ = CDF of the normal distribution

$S_t$ = spot price of an asset

$K$ = strike price

$r$ = risk-free interest rate

$t$ = time to maturity

$\sigma$ = volatility of the asset

## Getting started

The correct way to clone this repository to get the submodules is:
```sh
git clone --recursive git@github.com:signaloid/Signaloid-Demo-Finance-ArmstrongBookBlackScholesMonteCarloPricerExample.git
```

If you forgot to clone with `--recursive` and end up with empty submodule directories, you can remedy this with:
```sh
git submodule update --init
```

## Running the application on the Signaloid Cloud Developer Platform
To run this application on the [Signaloid Cloud Developer Platform](https://signaloid.io),
you need a Signaloid account. You can sign up for a Signaloid account using [this link](https://get.signaloid.io).

Once you have a Signaloid account, you can click the "add to signaloid.io" button at the
top of this README to connect this repository to the Signaloid Cloud Developer Platform
and run the application.

## Running the application locally
You can also compile and run this application locally, as a native Monte Carlo implementation
that uses the GNU Scientific Library (GSL)[^1] to generate samples for the input distributions.

### Prerequisites
The native build needs GNU Make, a C compiler, and GSL.

On Linux (Debian/Ubuntu):
```sh
sudo apt-get install -y build-essential libgsl-dev
```

On macOS, install the Xcode Command Line Tools and then GSL with [Homebrew](https://brew.sh):
```sh
xcode-select --install
brew install gsl
```

### Compilation
From the repository root:
```sh
make local-build
```

This builds the native Monte Carlo executable `demo-native-mc` at the repository root,
against the UxHw® compatibility shim in `submodules/compat`.
Run `make clean` to remove the build artifacts.

### Execution
Run the application in Monte Carlo mode with 10,000 iterations for the call option price:
```sh
./demo-native-mc -M 10000 -S 0
```

The application writes the output samples to a file called `data.out`.
The first line of `data.out` has the execution time of the Monte Carlo implementation in microseconds (μs).
Each of the next lines has one output sample.
Monte Carlo mode needs a single output (`-S 0` or `-S 1`).

## Inputs
The inputs of this application are the spot price of the asset ($S_t$), the strike price ($K$),
the risk-free interest rate ($r$), the time to maturity ($t$), and the volatility of the asset ($\sigma$).
These values are constants defined in `src/kernel.h`.
The application models the Gaussian increment of the logarithm of the stock price with a call to `UxHwDoubleGaussDist(0, 1)`.

## Outputs
The output can be the call option price ($C$) or the put option price ($P$) of the asset.
Select between the different outputs using the `-S` command-line option:
- `-S 0`: Calculates the call option price.


- `-S 1`: Calculates the put option price.


- `-S 2`: Calculates both option prices. This is the default.


## Usage
```
Example: Armstrong Book Black-Scholes Monte Carlo Pricer - Signaloid version

	[-o, --output <Path to output CSV file : str>] (Specify the output file.)
	[-S, --select-output <output : int (Default: 2)>] (Compute 0-indexed output. Calculate all possible outputs if equal to 2.)
	[-M, --multiple-executions <Number of executions : int (Default: 1)>] (Number of Monte Carlo iterations, for native Monte Carlo execution.)
	[-T, --time] (Timing mode: Times and prints the timing of the kernel execution.)
	[-j, --json] (Print output in JSON format.)
	[-h, --help] (Display this help message.)
```

When running on the Signaloid Cloud Developer Platform, you do not need to set `-M`.
The platform's distribution arithmetic gives the output distributions in a single execution.

---

[^1]: [GNU Scientific Library](https://www.gnu.org/software/gsl/).
