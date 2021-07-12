#pragma once

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The basic module for MapWindow version 6.0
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
// The Initial Developer to integrate this code into MapWindow 6.0 is Ted Dunsford.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections;
using namespace System::Text;

using namespace MapWindow::Analysis::Topology::Utilities;

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Precision
			{
				/// <summary> 
				/// Determines the maximum number of common most-significant
				/// bits in the mantissa of one or numbers.
				/// Can be used to compute the double-precision number which
				/// is represented by the common bits.
				/// If there are no common bits, the number computed is 0.0.
				/// </summary>
				public ref class CommonBits
				{
					/// <summary>
					/// Computes the bit pattern for the sign and exponent of a
					/// double-precision number.
					/// </summary>
					/// <param name="num"></param>
					/// <returns>The bit pattern for the sign and exponent.</returns>
				public:
					static Int64 SignExpBits(Int64 num);

					/// <summary>
					/// This computes the number of common most-significant bits in the mantissas
					/// of two double-precision numbers.
					/// It does not count the hidden bit, which is always 1.
					/// It does not determine whether the numbers have the same exponent - if they do
					/// not, the value computed by this function is meaningless.
					/// </summary>
					/// <param name="num1"></param>
					/// /// <param name="num2"></param>
					/// <returns>The number of common most-significant mantissa bits.</returns>
					static int NumCommonMostSigMantissaBits(Int64 num1, Int64 num2);

					/// <summary>
					/// Zeroes the lower n bits of a bitstring.
					/// </summary>
					/// <param name="bits">The bitstring to alter.</param>
					/// <param name="nBits">the number of bits to zero.</param>
					/// <returns>The zeroed bitstring.</returns>
					static Int64 ZeroLowerBits(Int64 bits, int nBits);

					/// <summary>
					/// Extracts the i'th bit of a bitstring.
					/// </summary>
					/// <param name="bits">The bitstring to extract from.</param>
					/// <param name="i">The bit to extract.</param>
					/// <returns>The value of the extracted bit.</returns>
					static int GetBit(Int64 bits, int i);

				private:
					bool isFirst = true;
					int commonMantissaBitsCount = 53;
					Int64 commonBits = 0;
					Int64 commonSignExp = 0;

					/// <summary>
					/// 
					/// </summary>
				public:
					CommonBits();

					/// <summary>
					/// 
					/// </summary>
					/// <param name="num"></param>
					virtual void Add(double num);

					/// <summary>
					/// 
					/// </summary>
					property double Common
					{
						virtual double get();
					}

					/// <summary>
					/// A representation of the Double bits formatted for easy readability
					/// </summary>
					/// <param name="bits"></param>
					/// <returns></returns>
					virtual String ^ToString(Int64 bits);
				};
			}
		}
	}
}
