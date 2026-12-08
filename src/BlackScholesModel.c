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
 *	Derived from https://nms.kcl.ac.uk/john.armstrong/cppbook/chapter9/browse/FMLib9/BlackScholesModel.cpp.html
 */
#include <stddef.h>
#include <math.h>
#include <uxhw.h>
#include "common.h"
#include "BlackScholesModel.h"

void
generatePricePath(const BlackScholesModel * bsm, double endDate, size_t numberOfSteps, double drift, double *  pathArray)
{
	double  dt;
	double  a;
	double  b;
	double  currentLogS;
	double  logS;
	double  dLogS;

	if (pathArray == NULL)
	{
		fatal("Error %s %d: pathArray pointer is NULL\n", __FILE__, __LINE__);
	}

	dt          = (endDate - bsm->startDate) / ((double) numberOfSteps);
	a           = (drift - bsm->volatility * bsm->volatility * 0.5) * dt;
	b           = bsm->volatility * sqrt(dt);
	currentLogS = log(bsm->startStockPrice);

	for (size_t i = 0; i < numberOfSteps; i++)
	{
		dLogS           = a + b * UxHwDoubleGaussDist(0.0, 1.0);
		logS            = currentLogS + dLogS;
		pathArray[i]    = exp(logS);
		currentLogS     = logS;
	}

	return;
}
