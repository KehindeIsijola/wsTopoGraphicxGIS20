#include "CoordinateF.h"
#include "Coordinate.h"
#include "FloatVector3.h"
#include "CoordinateMismatchException.h"

using namespace System;
using namespace System::ComponentModel;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		float CoordinateF::X::get()
		{
			return _x;
		}

		void CoordinateF::X::set(float value)
		{
			_x = value;
		}

		float CoordinateF::Y::get()
		{
			return _y;
		}

		void CoordinateF::Y::set(float value)
		{
			_y = value;
		}

		float CoordinateF::Z::get()
		{
			return _z;
		}

		void CoordinateF::Z::set(float value)
		{
			_z = value;
		}

		float CoordinateF::M::get()
		{
			return _m;
		}

		void CoordinateF::M::set(float value)
		{
			_m = value;
		}

		CoordinateF::CoordinateF(FloatVector3 floatVector)
		{
			_x = floatVector.X;
			_y = floatVector.Y;
			_z = floatVector.Z;
			_m = float::NaN;
		}

		CoordinateF::CoordinateF(float x, float y, float z, float m)
		{
			_x = x;
			_y = y;
			_z = z;
			_m = m;
		}

		CoordinateF::CoordinateF(float x, float y, float z)
		{
			_x = x;
			_y = y;
			_z = z;
			_m = 0;
		}

		CoordinateF::CoordinateF(Geometries::Coordinate ^coordinate)
		{
			_x = Convert::ToSingle(coordinate->X);
			_y = Convert::ToSingle(coordinate->Y);
			_z = Convert::ToSingle(coordinate->Z);
		}

		CoordinateF::CoordinateF() : CoordinateF(0.0F, 0.0F, 0, 0)
		{
		}

		CoordinateF::CoordinateF(float x, float y) : CoordinateF(x, y, 0.0F, 0.0F)
		{
		}

		CoordinateF ^CoordinateF::CoordinateValue::get()
		{
			return this;
		}

		void CoordinateF::CoordinateValue::set(CoordinateF ^value)
		{
			_x = value->X;
			_y = value->Y;
			_z = value->Z;
			_m = value->M;
		}

		bool CoordinateF::Equals2D(CoordinateF ^coordinate)
		{
			CoordinateF ^coordF = coordinate;
			if (coordF == nullptr)
			{
				if (_x != coordinate->X)
				{
					return false;
				}
				if (_y != coordinate->Y)
				{
					return false;
				}
			}
			else
			{
				// Compare at the float level if possible.
				if (_x != coordF->X)
				{
					return false;
				}
				if (_y != coordF->Y)
				{
					return false;
				}

			}
			return true;

		}

		bool CoordinateF::Equals(Object ^other)
		{
			if (other == nullptr)
			{
				return false;
			}
			if (!(dynamic_cast<Coordinate^>(other) != nullptr))
			{
				return false;
			}
			return Equals2D(safe_cast<CoordinateF^>(other));
		}

		bool CoordinateF::operator == (CoordinateF ^obj1, Coordinate ^obj2)
		{
			return Equals(obj1, obj2);
		}

		bool CoordinateF::operator != (CoordinateF ^obj1, Coordinate ^obj2)
		{
			return !(obj1 == obj2);
		}

		int CoordinateF::CompareTo(Object ^other)
		{
			Coordinate ^otherCoord = dynamic_cast<Coordinate^>(other);
			if (otherCoord == nullptr)
			{
				throw gcnew ArgumentException(MessageStrings::ArgumentCouldNotBeCast_S1_S2->Replace("%S1","other")->Replace("%S2","ICoordinate"));
			}
			if (_x < otherCoord->X)
			{
				return -1;
			}
			if (_x > otherCoord->X)
			{
				return 1;
			}
			if (_y < otherCoord->Y)
			{
				return -1;
			}
			if (_y > otherCoord->Y)
			{
				return 1;
			}
			return 0;
		}

		bool CoordinateF::Equals3D(CoordinateF ^other)
		{
			CoordinateF ^coordF = other;
			if (coordF == nullptr)
			{
				return (_x == other->X) && (_y == other->X) && ((_z == other->Z) || (Double::IsNaN(_z) && Double::IsNaN(other->Z)));
			}
			return (_x == coordF->X) && (_y == coordF->Y) && (_z == coordF->Z) || (float::IsNaN(_z) && float::IsNaN(coordF->Z));
		}

		String ^CoordinateF::ToString()
		{
			return "(" + _x + ", " + _y + ", " + _z + ")";
		}

		Object ^CoordinateF::Clone()
		{
			return gcnew Coordinate(_x, _y, _z, _m);
		}

		Coordinate ^CoordinateF::Copy()
		{
			return gcnew Coordinate(_x, _y, _z, _m);
		}

		double CoordinateF::Distance(Coordinate ^coordinate)
		{
			double dx = _x - coordinate->X;
			double dy = _y - coordinate->Y;
			return Math::Sqrt(dx * dx + dy * dy);
		}

		double CoordinateF::HyperDistance(Coordinate ^coordinate)
		{
			if (coordinate->NumOrdinates != NumOrdinates)
			{
				throw gcnew CoordinateMismatchException();
			}
			array<double> ^vals = coordinate->ToArray();
			double diff = vals[0] - Convert::ToDouble(_x);
			double sqrDist = diff * diff;
			diff = vals[1] - Convert::ToDouble(_y);
			sqrDist += diff * diff;
			diff = vals[2] - Convert::ToDouble(_z);
			sqrDist += diff * diff;

			return Math::Sqrt(sqrDist);
		}

		int CoordinateF::GetHashCode()
		{
			int result = 17;
			result = 37 * result + GetHashCode(X);
			result = 37 * result + GetHashCode(Y);
			return result;
		}

		int CoordinateF::GetHashCode(double x)
		{
			Int64 f = BitConverter::DoubleToInt64Bits(x);
			return safe_cast<int>(f ^ (f >> 32));
		}

		CoordinateF ^CoordinateF::operator + (CoordinateF ^coord1, Coordinate ^coord2)
		{
			// returns Coordinate as a specific implementatino of ICoordinate
			return gcnew CoordinateF(coord1->X + Convert::ToSingle(coord2->X), coord1->Y + Convert::ToSingle(coord2->Y), coord1->Z + Convert::ToSingle(coord2->Z));
		}

		CoordinateF ^CoordinateF::operator + (CoordinateF ^coord1, float d)
		{
			return gcnew CoordinateF(coord1->X + d, coord1->Y + d, coord1->Z + d);
		}

		CoordinateF ^CoordinateF::operator + (float d, CoordinateF ^coord1)
		{
			return coord1 + d;
		}

		CoordinateF ^CoordinateF::operator * (CoordinateF ^coord1, Coordinate ^coord2)
		{
			return gcnew CoordinateF(coord1->X * Convert::ToSingle(coord2->X), coord1->Y * Convert::ToSingle(coord2->Y), coord1->Z * Convert::ToSingle(coord2->Z));
		}

		CoordinateF ^CoordinateF::operator * (CoordinateF ^coord1, float d)
		{
			return gcnew CoordinateF(coord1->X * d, coord1->Y * d, coord1->Z * d);
		}

		CoordinateF ^CoordinateF::operator * (float d, CoordinateF ^coord1)
		{
			return coord1 * d;
		}

		CoordinateF ^CoordinateF::operator - (CoordinateF ^coord1, Coordinate ^coord2)
		{
			return gcnew CoordinateF(coord1->X - Convert::ToSingle(coord2->X), coord1->Y - Convert::ToSingle(coord2->Y), coord1->Z - Convert::ToSingle(coord2->Z));
		}

		CoordinateF ^CoordinateF::operator - (CoordinateF ^coord1, float d)
		{
			return gcnew CoordinateF(coord1->X - d, coord1->Y - d, coord1->Z - d);
		}

		CoordinateF ^CoordinateF::operator - (float d, CoordinateF ^coord1)
		{
			return coord1 - d;
		}

		CoordinateF ^CoordinateF::operator / (CoordinateF ^coord1, Coordinate ^coord2)
		{
			return gcnew CoordinateF(coord1->X / Convert::ToSingle(coord2->X), coord1->Y / Convert::ToSingle(coord2->Y), coord1->Z / Convert::ToSingle(coord2->Z));
		}

		CoordinateF ^CoordinateF::operator / (CoordinateF ^coord1, float d)
		{
			return gcnew CoordinateF(coord1->X / d, coord1->Y / d, coord1->Z / d);
		}

		CoordinateF ^CoordinateF::operator / (float d, CoordinateF ^coord1)
		{
			return coord1 / d;
		}

		double CoordinateF::default::get(int index)
		{
			if (index == 0)
			{
				return Convert::ToDouble(_x);
			}
			if (index == 1)
			{
				return Convert::ToDouble(_y);
			}
			if (index == 2)
			{
				return Convert::ToDouble(_z);
			}
			return 0;
		}

		void CoordinateF::default::set(int index, double value)
		{
			if (index == 0)
			{
				_x = Convert::ToSingle(value);
			}
			if (index == 1)
			{
				_y = Convert::ToSingle(value);
			}
			if (index == 2)
			{
				_z = Convert::ToSingle(value);
			}
		}

		array<double> ^CoordinateF::ToArray()
		{
			return gcnew array<double> {Convert::ToSingle(_x), Convert::ToSingle(_y), Convert::ToSingle(_z)};
		}

		int CoordinateF::NumOrdinates::get()
		{
			return 3;
		}

		array<double> ^CoordinateF::Values::get()
		{
			return gcnew array<double> {Convert::ToSingle(_x), Convert::ToSingle(_y), Convert::ToSingle(_z)};
		}

		void CoordinateF::Values::set(array<double> ^value)
		{
			if (value->GetLength(0) > 0)
			{
				_x = Convert::ToSingle(value[0]);
			}
			if (value->GetLength(0) > 1)
			{
				_y = Convert::ToSingle(value[1]);
			}
			if (value->GetLength(0) > 2)
			{
				_z = Convert::ToSingle(value[2]);
			}
		}
	}
}
