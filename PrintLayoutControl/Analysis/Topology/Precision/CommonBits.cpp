#include "CommonBits.h"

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

				Int64 CommonBits::SignExpBits(Int64 num)
				{
					return num >> 52;
				}

				int CommonBits::NumCommonMostSigMantissaBits(Int64 num1, Int64 num2)
				{
					int count = 0;
					for (int i = 52; i >= 0; i--)
					{
						if (GetBit(num1, i) != GetBit(num2, i))
						{
							return count;
						}
						count++;
					}
					return 52;
				}

				Int64 CommonBits::ZeroLowerBits(Int64 bits, int nBits)
				{
					Int64 invMask = (1LL << nBits) - 1LL;
					Int64 mask = ~invMask;
					Int64 zeroed = bits & mask;
					return zeroed;
				}

				int CommonBits::GetBit(Int64 bits, int i)
				{
					Int64 mask = (1LL << i);
					return (bits & mask) != 0 ? 1 : 0;
				}

				CommonBits::CommonBits()
				{
				}

				void CommonBits::Add(double num)
				{
					Int64 numBits = System::BitConverter::DoubleToInt64Bits(num);
					if (isFirst)
					{
						commonBits = numBits;
						commonSignExp = SignExpBits(commonBits);
						isFirst = false;
						return;
					}

					Int64 numSignExp = SignExpBits(numBits);
					if (numSignExp != commonSignExp)
					{
						commonBits = 0;
						return;
					}
					commonMantissaBitsCount = NumCommonMostSigMantissaBits(commonBits, numBits);
					commonBits = ZeroLowerBits(commonBits, 64 - (12 + commonMantissaBitsCount));
				}

				double CommonBits::Common::get()
				{
					return System::BitConverter::Int64BitsToDouble(commonBits);
				}

				String ^CommonBits::ToString(Int64 bits)
				{
					double x = System::BitConverter::Int64BitsToDouble(bits);
					String ^numStr = HexConverter::ConvertAny2Any(bits.ToString(), 10, 2);
					String ^padStr = "0000000000000000000000000000000000000000000000000000000000000000" + numStr;
					String ^bitStr = padStr->Substring(padStr->Length - 64);
					String ^str = bitStr->Substring(0, 1) + "  " + bitStr->Substring(1, 12) + "(exp) "
								 + bitStr->Substring(12) + " [ " + x + " ]";
					return str;
				}
			}
		}
	}
}
