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

#include "kernel.h"
#include "kernel-uxhw.h"

double
uxhwPricePutOption(const BlackScholesModel * model, const PutOption * option)
{
	double payoff = blackScholesModelPutOptionPayoff(stockPriceAtMaturity(model, option->maturity), option);

	return discountFactor(model, option->maturity) * payoff;
}

double
uxhwPriceCallOption(const BlackScholesModel * model, const CallOption * option)
{
	double payoff = blackScholesModelCallOptionPayoff(stockPriceAtMaturity(model, option->maturity), option);

	return discountFactor(model, option->maturity) * payoff;
}
