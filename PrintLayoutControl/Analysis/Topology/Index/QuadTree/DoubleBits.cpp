#include "DoubleBits.h"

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

					double DoubleBits::PowerOf2(int exp)
					{
						if (exp > 1023 || exp < -1022)
						{
							throw gcnew ArgumentException("Exponent out of bounds");
						}
						Int64 expBias = exp + ExponentBias;
						Int64 bits = safe_cast<Int64>(expBias) << 52;
						return System::BitConverter::Int64BitsToDouble(bits);
					}

					int DoubleBits::GetExponent(double d)
					{
						DoubleBits ^db = gcnew DoubleBits(d);
						return db->Exponent;
					}

					double DoubleBits::TruncateToPowerOfTwo(double d)
					{
						DoubleBits ^db = gcnew DoubleBits(d);
						db->ZeroLowerBits(52);
						return db->Double;
					}

					String ^DoubleBits::ToBinaryString(double d)
					{
						DoubleBits ^db = gcnew DoubleBits(d);
						return db->ToString();
					}

					double DoubleBits::MaximumCommonMantissa(double d1, double d2)
					{
						if (d1 == 0.0 || d2 == 0.0)
						{
							return 0.0;
						}

						DoubleBits ^db1 = gcnew DoubleBits(d1);
						DoubleBits ^db2 = gcnew DoubleBits(d2);

						if (db1->Exponent != db2->Exponent)
						{
							return 0.0;
						}

						int maxCommon = db1->NumCommonMantissaBits(db2);
						db1->ZeroLowerBits(64 - (12 + maxCommon));
						return db1->Double;
					}

					DoubleBits::DoubleBits(double x)
					{
						this->x = x;
						xBits = System::BitConverter::DoubleToInt64Bits(x);
					}

					double DoubleBits::Double::get()
					{
						return System::BitConverter::Int64BitsToDouble(xBits);
					}

					int DoubleBits::BiasedExponent::get()
					{
						int signExp = safe_cast<int>(xBits >> 52);
						int exp = signExp & 0x07ff;
						return exp;
					}

					int DoubleBits::Exponent::get()
					{
						return BiasedExponent - ExponentBias;
					}

					void DoubleBits::ZeroLowerBits(int nBits)
					{
						Int64 invMask = (1LL << nBits) - 1LL;
						Int64 mask = ~invMask;
						xBits &= mask;
					}

					int DoubleBits::GetBit(int i)
					{
						Int64 mask = (1LL << i);
						return (xBits & mask) != 0 ? 1 : 0;
					}

					int DoubleBits::NumCommonMantissaBits(DoubleBits ^db)
					{
						for (int i = 0; i < 52; i++)
						{
						if (GetBit(i) != db->GetBit(i))
						{
							return i;
						}
						}
						return 52;
					}

					String ^DoubleBits::ToString()
					{
						String ^numStr = HexConverter::ConvertAny2Any(xBits.ToString(), 10, 2);

						// 64 zeroes!
						String ^zero64 = "0000000000000000000000000000000000000000000000000000000000000000";
						String ^padStr = zero64 + numStr;
						String ^bitStr = padStr->Substring(padStr->Length - 64);
						String ^str = bitStr->Substring(0, 1) + "  "
							+ bitStr->Substring(1, 12) + "(" + Exponent + ") "
							+ bitStr->Substring(12) + " [ " + x + " ]";
						return str;
					}
				}
			}
		}
	}
}
