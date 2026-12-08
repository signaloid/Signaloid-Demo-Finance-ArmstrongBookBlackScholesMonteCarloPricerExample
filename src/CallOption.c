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
 *	Derived from https://nms.kcl.ac.uk/john.armstrong/cppbook/chapter9/browse/FMLib9/CallOption.cpp.html
 */
#include <float.h>
#include <uxhw.h>
#include "CallOption.h"

double
blackScholesModelCallOptionPayoff(double stockPriceAtMaturity, const CallOption * option)
{
	double  difference;
	double  truncated;
	double  strikeFraction;

	/*
	 *	We need to do two things here:
	 *	1.	Capture the part of the distribution that satisfies the strike price.
	 *		We achieve this by taking the part of the distribution with positive
	 *		support.
	 *	2.	Capture the fact that only a fraction of the paths satisfy the strike
	 *		price. We compute strikeFraction = UxHwDoubleProbabilityGT(difference, 0)
	 *		and either use that to make a mixture of strike-exceeding payoff and zero
	 *		payoff, or multiply the mean of the truncated distribution by that.
	 *		Note: Because of the current semantics of UxHwDoubleProbabilityGT(),
	 *		we have to make sure the distribution value is in the first argument.
	 */
	difference      = stockPriceAtMaturity - option->strikePrice;
	truncated       = UxHwDoubleLimitDistributionSupport(difference, 0, DBL_MAX);
	strikeFraction  = UxHwDoubleProbabilityGT(difference, 0);

	return UxHwDoubleMixture(truncated, 0, strikeFraction);
}
