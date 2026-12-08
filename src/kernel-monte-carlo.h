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


/*
 *	Adapted from the https://nms.kcl.ac.uk/john.armstrong/cppbook/chapter9/browse/FMLib9/MonteCarloPricer.cpp.html
 */

#pragma once

#include <stddef.h>
#include "kernel.h"

/**
 *	@brief	Calculates the put option price for a number of Monte Carlo paths.
 *
 *	@param	model				: A pointer to the Black-Scholes Model struct.
 *	@param	option				: A pointer to the put option struct.
 *	@param	numberOfMonteCarloPaths		: The number of Monte Carlo paths to run the simulation for.
 *	@param	monteCarloOutputSamples		: A pointer to the array where the discounted payoff of each path is saved, or `NULL`.
 *	@return	double				: The put option price, the mean of the discounted payoffs.
 */
double
monteCarloPricePutOption(
	const BlackScholesModel *   model,
	const PutOption *           option,
	size_t                      numberOfMonteCarloPaths,
	double *                    monteCarloOutputSamples);

/**
 *	@brief	Calculates the call option price for a number of Monte Carlo paths.
 *
 *	@param	model				: A pointer to the Black-Scholes Model struct.
 *	@param	option				: A pointer to the call option struct.
 *	@param	numberOfMonteCarloPaths		: The number of Monte Carlo paths to run the simulation for.
 *	@param	monteCarloOutputSamples		: A pointer to the array where the discounted payoff of each path is saved, or `NULL`.
 *	@return	double				: The call option price, the mean of the discounted payoffs.
 */
double
monteCarloPriceCallOption(
	const BlackScholesModel *   model,
	const CallOption *          option,
	size_t                      numberOfMonteCarloPaths,
	double *                    monteCarloOutputSamples);
