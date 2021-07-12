#pragma once
#include "/TopoGraphicxGIS20/PrintLayoutControl/Analysis/Topology/Utilities/HexConverter.h"

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/  Alternately, you can access an earlier version of this content from
// the Net Topology Suite, which is protected by the GNU Lesser Public License
// http://www.gnu.org/licenses/lgpl.html and the sourcecode for the Net Topology Suite
// can be obtained here: http://sourceforge.net/projects/nts.
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from the Net Topology Suite
//
// The Initial Developer to integrate this code into TopoGraphicxGIS 6.0 is Ted Dunsford.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace TopoGraphicxGIS::Analysis::Topology::Utilities;

namespace TopoGraphicxGIS
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Index
			{
				namespace Quadtree
				{
					/// <summary>
					/// DoubleBits manipulates Double numbers
					/// by using bit manipulation and bit-field extraction.
					/// For some operations (such as determining the exponent)
					/// this is more accurate than using mathematical operations
					/// (which suffer from round-off error).
					/// The algorithms and constants in this class
					/// apply only to IEEE-754 double-precision floating point format.
					/// </summary>
					public ref class DoubleBits
					{
						/// <summary>
						/// 
						/// </summary>
					public:
						static constexpr int ExponentBias = 1023;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="exp"></param>
						/// <returns></returns>
						static double PowerOf2(int exp);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="d"></param>
						/// <returns></returns>
						static int GetExponent(double d);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="d"></param>
						/// <returns></returns>
						static double TruncateToPowerOfTwo(double d);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="d"></param>
						/// <returns></returns>
						static String ^ToBinaryString(double d);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="d1"></param>
						/// <param name="d2"></param>
						/// <returns></returns>
						static double MaximumCommonMantissa(double d1, double d2);

					private:
						double x = 0;
						Int64 xBits = 0;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="x"></param>
					public:
						DoubleBits(double x);

						/// <summary>
						/// 
						/// </summary>
						property double Double
						{
							virtual double get();
						}

						/// <summary>
						/// Determines the exponent for the number.
						/// </summary>
						property int BiasedExponent
						{
							virtual int get();
						}

						/// <summary>
						/// Determines the exponent for the number.
						/// </summary>
						property int Exponent
						{
							virtual int get();
						}

						/// <summary>
						/// 
						/// </summary>
						/// <param name="nBits"></param>
						virtual void ZeroLowerBits(int nBits);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="i"></param>
						/// <returns></returns>
						virtual int GetBit(int i);

						/// <summary> 
						/// This computes the number of common most-significant bits in the mantissa.
						/// It does not count the hidden bit, which is always 1.
						/// It does not determine whether the numbers have the same exponent - if they do
						/// not, the value computed by this function is meaningless.
						/// </summary>
						/// <param name="db"></param>
						/// <returns> The number of common most-significant mantissa bits.</returns>
						virtual int NumCommonMantissaBits(DoubleBits ^db);

						/// <summary>
						/// A representation of the Double bits formatted for easy readability.
						/// </summary>
						virtual String ^ToString() override;
					};
				}
			}
		}
	}
}
