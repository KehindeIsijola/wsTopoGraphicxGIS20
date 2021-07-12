#include "Coordinate.h"

using namespace System;
using namespace Serialization;

namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		Coordinate::Coordinate()
		{
			X = double::NaN;
			Y = double::NaN;
			Z = double::NaN;
			M = double::NaN;
		}

		Coordinate::Coordinate(double x, double y)
		{
			X = x;
			Y = y;
			Z = double::NaN;
			M = double::NaN;
		}

		Coordinate::Coordinate(double x, double y, double z)
		{
			X = x;
			Y = y;
			Z = z;
			M = double::NaN;
		}

		Coordinate::Coordinate(array<double> ^values)
		{
			if (values->Length > 0)
			{
				X = values[0];
			}
			if (values->Length > 1)
			{
				Y = values[1];
			}
			if (values->Length > 2)
			{
				Z = values[2];
			}
		}

		Coordinate::Coordinate(ICoordinate ^c)
		{
			array<double> ^values = c->Values;
			if (values->Length > 0)
			{
				X = values[0];
			}
			if (values->Length > 1)
			{
				Y = values[1];
			}
			if (values->Length > 2)
			{
				Z = values[2];
			}
			M = c->M;
		}

		Coordinate::Coordinate(Coordinate ^c)
		{
			X = c->X;
			Y = c->Y;
			Z = c->Z;
			M = c->M;
		}

		Coordinate::Coordinate(double x, double y, double z, double m)
		{
			X = x;
			Y = y;
			Z = z;
			M = m;
		}

		bool Coordinate::Equals(Object ^obj)
		{
			if (dynamic_cast<Coordinate^>(obj) != nullptr == false)
			{
				ICoordinate ^ic = dynamic_cast<ICoordinate^>(obj);
				if (ic == nullptr)
				{
					return false;
				}
				if (double::IsNaN(Z))
				{
					return (ic->X == X && ic->Y == Y);
				}
				return (ic->X == X && ic->Y == Y && ic->Z == Z);
			}
			Coordinate ^c = safe_cast<Coordinate^>(obj);
			if (double::IsNaN(Z))
			{
				return (c->X == X && c->Y == Y);
			}
			return (c->X == X && c->Y == Y && c->Z == Z);
		}

		int Coordinate::GetHashCode()
		{
			return __super::GetHashCode();
		}

		array<double> ^Coordinate::ToArray()
		{
			return double::IsNaN(Z) ? gcnew array<double>{X, Y} : gcnew array<double>{X, Y, Z};
		}

		double Coordinate::Distance(Coordinate ^end)
		{
			double dx = end->X - X;
			double dy = end->Y - Y;
			return Math::Sqrt(dx * dx + dy * dy);
		}

		bool Coordinate::Equals2D(Coordinate ^b)
		{
			if (X == b->X && Y == b->Y)
			{
				return true;
			}
			return false;

		}

		bool Coordinate::Equals3D(Coordinate ^b)
		{
			return (X == b->X) && (Y == b->Y) && ((Z == b->Z) || (Double::IsNaN(Z) && Double::IsNaN(b->Z)));
		}

		double Coordinate::HyperDistance(Coordinate ^b)
		{
			if (NumOrdinates != b->NumOrdinates)
			{
				throw gcnew CoordinateMismatchException();
			}
			double sqrDist = 0;
			array<double> ^aVals = ToArray();
			array<double> ^bVals = b->ToArray();
			for (int i = 0; i < NumOrdinates; i++)
			{
				double diff = bVals[i] - aVals[i];
				sqrDist += diff * diff;
			}
			return Math::Sqrt(sqrDist);
		}

		String ^Coordinate::ToString()
		{
			String ^result = "(" + X;
			for (int i = 1; i < NumOrdinates; i++)
			{
				result += ", " + this[i];
			}
			result += ")";
			return result;
		}

		bool Coordinate::IsEmpty()
		{
			return (double::IsNaN(X) || double::IsNaN(Y));
		}

		Coordinate ^Coordinate::Empty::get()
		{
			return gcnew Coordinate(double::NaN, double::NaN);
		}

		double Coordinate::default::get(int index)
		{
			switch (index)
			{
				case 0:
					return X;
				case 1:
					return Y;
				case 2:
					return Z;
			}
			throw gcnew IndexOutOfRangeException();
		}

		void Coordinate::default::set(int index, double value)
		{
			switch (index)
			{
				case 0:
					X = value;
					return;
				case 1:
					Y = value;
					return;
				case 2:
					Z = value;
					return;
			}
		}

		int Coordinate::NumOrdinates::get()
		{
			return double::IsNaN(Z) ? 2 : 3;
		}

		int Coordinate::CompareTo(Object ^other)
		{
			Coordinate ^otherCoord = dynamic_cast<Coordinate^>(other);
			if (otherCoord == nullptr)
			{
				throw gcnew ArgumentException(MessageStrings::ArgumentCouldNotBeCast_S1_S2->Replace("%S1", "other")->Replace("%S2", "ICoordinate"));
			}
			if (X < otherCoord->X)
			{
				return -1;
			}
			if (X > otherCoord->X)
			{
				return 1;
			}
			if (Y < otherCoord->Y)
			{
				return -1;
			}
			if (Y > otherCoord->Y)
			{
				return 1;
			}
			return 0;
		}

		int Coordinate::CompareTo(Coordinate ^other)
		{
			Coordinate ^otherCoord = other;
			if (otherCoord == nullptr)
			{
				throw gcnew ArgumentException(MessageStrings::ArgumentCouldNotBeCast_S1_S2->Replace("%S1", "other")->Replace("%S2", "ICoordinate"));
			}
			if (X < otherCoord->X)
			{
				return -1;
			}
			if (X > otherCoord->X)
			{
				return 1;
			}
			if (Y < otherCoord->Y)
			{
				return -1;
			}
			if (Y > otherCoord->Y)
			{
				return 1;
			}
			return 0;
		}

		bool Coordinate::operator == (Coordinate ^obj1, Coordinate ^obj2)
		{
			return Equals(obj1, obj2);
		}

		bool Coordinate::operator != (Coordinate ^obj1, Coordinate ^obj2)
		{
			return !(obj1 == obj2);
		}

		Coordinate ^Coordinate::operator + (Coordinate ^coord1, Coordinate ^coord2)
		{
			// returns Coordinate as a specific implementatino of ICoordinate
			return gcnew Coordinate(coord1->X + coord2->X, coord1->Y + coord2->Y, coord1->Z + coord2->Z);
		}

		Coordinate ^Coordinate::operator + (Coordinate ^coord1, double d)
		{
			return gcnew Coordinate(coord1->X + d, coord1->Y + d, coord1->Z + d);
		}

		Coordinate ^Coordinate::operator + (double d, Coordinate ^coord1)
		{
			return coord1 + d;
		}

		Coordinate ^Coordinate::operator * (Coordinate ^coord1, Coordinate ^coord2)
		{
			return gcnew Coordinate(coord1->X * coord2->X, coord1->Y * coord2->Y, coord1->Z * coord2->Z);
		}

		Coordinate ^Coordinate::operator * (Coordinate ^coord1, double d)
		{
			return gcnew Coordinate(coord1->X * d, coord1->Y * d, coord1->Z * d);
		}

		Coordinate ^Coordinate::operator * (double d, Coordinate ^coord1)
		{
			return coord1 * d;
		}

		Coordinate ^Coordinate::operator - (Coordinate ^coord1, Coordinate ^coord2)
		{
			return gcnew Coordinate(coord1->X - coord2->X, coord1->Y - coord2->Y, coord1->Z - coord2->Z);
		}

		Coordinate ^Coordinate::operator - (Coordinate ^coord1, double d)
		{
			return gcnew Coordinate(coord1->X - d, coord1->Y - d, coord1->Z - d);
		}

		Coordinate ^Coordinate::operator - (double d, Coordinate ^coord1)
		{
			return coord1 - d;
		}

		Coordinate ^Coordinate::operator / (Coordinate ^coord1, Coordinate ^coord2)
		{
			return gcnew Coordinate(coord1->X / coord2->X, coord1->Y / coord2->Y, coord1->Z / coord2->Z);
		}

		Coordinate ^Coordinate::operator / (Coordinate ^coord1, double d)
		{
			return gcnew Coordinate(coord1->X / d, coord1->Y / d, coord1->Z / d);
		}

		Coordinate ^Coordinate::operator / (double d, Coordinate ^coord1)
		{
			return coord1 / d;
		}

		Object ^Coordinate::Clone()
		{
			return MemberwiseClone();
		}
	}
}
