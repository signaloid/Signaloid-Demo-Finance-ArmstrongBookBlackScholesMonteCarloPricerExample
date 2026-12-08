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


#include <stddef.h>
#include <stdbool.h>
#include <math.h>
#include "kernel.h"
#include "kernel-uxhw.h"
#include "kernel-monte-carlo.h"

double
stockPriceAtMaturity(const BlackScholesModel * model, double maturity)
{
	double path[kNumberOfStepsUsedInMonteCarloPricer];

	generatePricePath(model, maturity, kNumberOfStepsUsedInMonteCarloPricer, model->riskFreeRate, path);

	return path[kNumberOfStepsUsedInMonteCarloPricer - 1];
}

double
discountFactor(const BlackScholesModel * model, double maturity)
{
	return exp(-model->riskFreeRate * (maturity - model->startDate));
}

double
calculateOutputUxHw(
	const KernelParameters *    parameters,
	size_t                      outputSelect,
	double *                    outputVariables)
{
	double  result              = 0;
	bool    calculateAllOutputs = (outputSelect == kOutputDistributionIndexMax);

	if (calculateAllOutputs || (outputSelect == kOutputDistributionIndexCallOptionPrice))
	{
		result = outputVariables[kOutputDistributionIndexCallOptionPrice] = uxhwPriceCallOption(
			&parameters->model,
			&parameters->callOption
		);
	}

	if (calculateAllOutputs || (outputSelect == kOutputDistributionIndexPutOptionPrice))
	{
		result = outputVariables[kOutputDistributionIndexPutOptionPrice] = uxhwPricePutOption(
			&parameters->model,
			&parameters->putOption
		);
	}

	return result;
}

double
calculateOutputMonteCarlo(
	const KernelParameters *    parameters,
	size_t                      outputSelect,
	size_t                      numberOfMonteCarloIterations,
	double *                    outputVariables,
	double *                    monteCarloOutputSamples)
{
	double  result              = 0;
	bool    calculateAllOutputs = (outputSelect == kOutputDistributionIndexMax);

	if (calculateAllOutputs || (outputSelect == kOutputDistributionIndexCallOptionPrice))
	{
		result = outputVariables[kOutputDistributionIndexCallOptionPrice] = monteCarloPriceCallOption(
			&parameters->model,
			&parameters->callOption,
			numberOfMonteCarloIterations,
			monteCarloOutputSamples
		);
	}

	if (calculateAllOutputs || (outputSelect == kOutputDistributionIndexPutOptionPrice))
	{
		result = outputVariables[kOutputDistributionIndexPutOptionPrice] = monteCarloPricePutOption(
			&parameters->model,
			&parameters->putOption,
			numberOfMonteCarloIterations,
			monteCarloOutputSamples
		);
	}

	return result;
}
