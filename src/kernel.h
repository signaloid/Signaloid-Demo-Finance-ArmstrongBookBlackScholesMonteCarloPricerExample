/*
 *	Copyright (c) 2024-2026, Signaloid.
 *
 *	Permission is hereby granted, free of charge, to any person obtaining a copy
 *	of this software and associated documentation files (the "Software"), to deal
 *	in the Software without restriction, including without limitation the rights
 *	to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 *	copies of the Software, and to permit persons to whom the Software is
 *	furnished to do so, subject to the following conditions:
 *
 *	The above copyright notice and this permission notice shall be included in all
 *	copies or substantial portions of the Software.
 *
 *	THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 *	IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 *	FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 *	AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 *	LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 *	OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 *	SOFTWARE.
 */


#pragma once

#include <stddef.h>
#include "BlackScholesModel.h"
#include "CallOption.h"
#include "PutOption.h"

typedef enum
{
	kOutputDistributionIndexCallOptionPrice = 0,
	kOutputDistributionIndexPutOptionPrice  = 1,
	kOutputDistributionIndexMax,
} OutputDistributionIndex;

typedef enum
{
	kNumberOfStepsUsedInMonteCarloPricer = 1,                   /* See https://nms.kcl.ac.uk/john.armstrong/cppbook/chapter9/browse/FMLib9/MonteCarloPricer.cpp.html */
} ExampleSpecificUtilityConstants;

/*
 *	These defaults are taken from https://nms.kcl.ac.uk/john.armstrong/cppbook/chapter9/browse/FMLib9/PutOption.cpp.html etc.
 */
#define kInputParameterDefaultBlackScholesModelDrift            (0.1)
#define kInputParameterDefaultBlackScholesModelStartStockPrice  (100.0)
#define kInputParameterDefaultBlackScholesModelVolatility       (0.1)
#define kInputParameterDefaultBlackScholesModelRiskFreeRate     (0.05)
#define kInputParameterDefaultBlackScholesModelStartDate        (1)
#define kInputParameterDefaultStrikePrice                       (105)
#define kInputParameterDefaultMaturity                          (2)

/**
 *	@brief	Model and option parameters consumed by the kernels. The caller
 *		populates it, so the kernels do not depend on the demo's
 *		`CommandLineArguments`.
 */
typedef struct
{
	BlackScholesModel   model;
	CallOption          callOption;
	PutOption           putOption;
} KernelParameters;

/**
 *	@brief	Simulates one price path of the Black-Scholes model up to the
 *		option maturity and returns the stock price at maturity.
 *
 *	@param	model		: A pointer to the Black-Scholes Model struct.
 *	@param	maturity	: The option maturity.
 *	@return	double		: The stock price at maturity.
 */
double
stockPriceAtMaturity(const BlackScholesModel * model, double maturity);

/**
 *	@brief	The factor that discounts a payoff at maturity back to the start
 *		date at the risk-free rate.
 *
 *	@param	model		: A pointer to the Black-Scholes Model struct.
 *	@param	maturity	: The option maturity.
 *	@return	double		: The discount factor.
 */
double
discountFactor(const BlackScholesModel * model, double maturity);

/**
 *	@brief	UxHw-mode calculation kernel. Calculates the selected output(s), which can be
 *		the put option price, the call option price, or both, using a single
 *		distributional evaluation.
 *
 *	@param	parameters		: The kernel parameters.
 *	@param	outputSelect		: Which output to compute, or `kOutputDistributionIndexMax` for all.
 *	@param	outputVariables		: Pointer to the array of output variables.
 *	@return	double			: Returns the last computed option price.
 */
double
calculateOutputUxHw(
	const KernelParameters *    parameters,
	size_t                      outputSelect,
	double *                    outputVariables);

/**
 *	@brief	Monte Carlo calculation kernel. Runs the Monte Carlo loop for the selected output(s), which can be
 *		the put option price, the call option price, or both.
 *
 *	@param	parameters			: The kernel parameters.
 *	@param	outputSelect			: Which output to compute, or `kOutputDistributionIndexMax` for all.
 *	@param	numberOfMonteCarloIterations	: Number of Monte Carlo iterations.
 *	@param	outputVariables			: Pointer to the array of output variables.
 *	@param	monteCarloOutputSamples		: Pointer to the array where the Monte Carlo output samples are stored.
 *	@return	double				: Returns the last computed option price.
 */
double
calculateOutputMonteCarlo(
	const KernelParameters *    parameters,
	size_t                      outputSelect,
	size_t                      numberOfMonteCarloIterations,
	double *                    outputVariables,
	double *                    monteCarloOutputSamples);
