#include "SlowCoordinate.h"

using namespace System;
using namespace System::ComponentModel;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		SlowCoordinate::SlowCoordinate(int numOrdinates)
		{
			_numOrdinates = numOrdinates;
			_values = gcnew array<double>(numOrdinates);
		}

		SlowCoordinate::SlowCoordinate(array<double> ^values)
		{
			_numOrdinates = values->GetLength(0);
			_values = values;
		}

		SlowCoordinate::SlowCoordinate(double x, double y, double z, double m)
		{
			_numOrdinates = 3;
			_values = gcnew array<double>{x, y, z};
			_m = m;
		}

		SlowCoordinate::SlowCoordinate(double x, double y, double z)
		{
			_numOrdinates = 3;
			_values = gcnew array<double> {x, y, z};
		}

		SlowCoordinate::SlowCoordinate(Coordinate ^coordinate)
		{
			_numOrdinates = coordinate->NumOrdinates;
			_values = gcnew array<double>(_numOrdinates);
			array<double> ^inVals = coordinate->ToArray();
			for (int I = 0; I < _numOrdinates; I++)
			{
				_values[I] = inVals[I];
			}
		}

		SlowCoordinate::SlowCoordinate()
		{
			_numOrdinates = 3;
			_values = gcnew array<double>(3);
		}

		SlowCoordinate::SlowCoordinate(double x, double y)
		{
			_numOrdinates = 2;
			_values = gcnew array<double> {x, y};
		}

		bool SlowCoordinate::Equals(Object ^other)
		{
			if (other == nullptr)
			{
				return false;
			}
			Coordinate ^c = dynamic_cast<Coordinate^>(other);
			if (c == nullptr)
			{
				return false;
			}
			int m = Math::Min(NumOrdinates, c->NumOrdinates);
			for (int I = 0; I < m; I++)
			{
				if (c[I] != _values[I])
				{
					return false;
				}
			}
			return true;
		}

		int SlowCoordinate::NumOrdinates::get()
		{
			return _numOrdinates;
		}

		double SlowCoordinate::default::get(int index)
		{
			return _values[index];
		}

		void SlowCoordinate::default::set(int index, double value)
		{
			_values[index] = value;
		}

		double SlowCoordinate::X::get()
		{
			if (_numOrdinates > 0)
			{
				return _values[0];
			}
			return 0;
		}

		void SlowCoordinate::X::set(double value)
		{
			if (_numOrdinates > 0)
			{
				_values[0] = value;
			}
		}

		double SlowCoordinate::Y::get()
		{
			if (_numOrdinates > 1)
			{
				return _values[1];
			}
			return 0;
		}

		void SlowCoordinate::Y::set(double value)
		{
			if (_numOrdinates > 1)
			{
				_values[1] = value;
			}
		}

		double SlowCoordinate::Z::get()
		{
			if (_numOrdinates > 2)
			{
				return _values[2];
			}
			return 0;
		}

		void SlowCoordinate::Z::set(double value)
		{
			if (_numOrdinates > 2)
			{
				_values[2] = value;
			}
		}

		double SlowCoordinate::M::get()
		{
			return _m;
		}

		void SlowCoordinate::M::set(double value)
		{
			_m = value;
		}

		bool SlowCoordinate::operator == (SlowCoordinate ^obj1, Coordinate ^obj2)
		{
			return Equals(obj1, obj2);
		}

		bool SlowCoordinate::operator != (SlowCoordinate ^obj1, Coordinate ^obj2)
		{
			return !(obj1 == obj2);
		}

		int SlowCoordinate::CompareTo(Object ^other)
		{
			Coordinate ^otherCoord = dynamic_cast<Coordinate^>(other);
			if (otherCoord == nullptr)
			{
				throw gcnew ArgumentException(MessageStrings::ArgumentCouldNotBeCast_S1_S2->Replace("%S1","other")->Replace("%S2","ICoordinate"));
			}
			if (_values[0] < otherCoord->X)
			{
				return -1;
			}
			if (_values[0] > otherCoord->X)
			{
				return 1;
			}
			if (_values[1] < otherCoord->Y)
			{
				return -1;
			}
			if (_values[1] > otherCoord->Y)
			{
				return 1;
			}
			return 0;
		}

		array<double> ^SlowCoordinate::Values::get()
		{
			return _values;
		}

		void SlowCoordinate::Values::set(array<double> ^value)
		{
			_values = value;
		}

		Object ^SlowCoordinate::Clone()
		{
			Coordinate ^c = dynamic_cast<Coordinate^>(MemberwiseClone());
			OnCopy(c);
			return c;
		}

		void SlowCoordinate::OnCopy(Coordinate ^copy)
		{
			// this is so that child classes can override the copy behavior if desired.
		}

		int SlowCoordinate::GetHashCode()
		{
			int result = 17;
			result = 37 * result + GetHashCode(X);
			result = 37 * result + GetHashCode(Y);
			return result;
		}

		int SlowCoordinate::GetHashCode(double x)
		{
			Int64 f = BitConverter::DoubleToInt64Bits(x);
			return safe_cast<int>(f ^ (f >> 32));
		}

		SlowCoordinate ^SlowCoordinate::operator + (SlowCoordinate ^coord1, Coordinate ^coord2)
		{
			// returns SlowCoordinate as a specific implementatino of ICoordinate
			return gcnew SlowCoordinate(coord1->X + coord2->X, coord1->Y + coord2->Y, coord1->Z + coord2->Z);
		}

		SlowCoordinate ^SlowCoordinate::operator + (SlowCoordinate ^coord1, double d)
		{
			return gcnew SlowCoordinate(coord1->X + d, coord1->Y + d, coord1->Z + d);
		}

		SlowCoordinate ^SlowCoordinate::operator + (double d, SlowCoordinate ^coord1)
		{
			return coord1 + d;
		}

		SlowCoordinate ^SlowCoordinate::operator * (SlowCoordinate ^coord1, Coordinate ^coord2)
		{
			return gcnew SlowCoordinate(coord1->X * coord2->X, coord1->Y * coord2->Y, coord1->Z * coord2->Z);
		}

		SlowCoordinate ^SlowCoordinate::operator * (SlowCoordinate ^coord1, double d)
		{
			return gcnew SlowCoordinate(coord1->X * d, coord1->Y * d, coord1->Z * d);
		}

		SlowCoordinate ^SlowCoordinate::operator * (double d, SlowCoordinate ^coord1)
		{
			return coord1 * d;
		}

		SlowCoordinate ^SlowCoordinate::operator - (SlowCoordinate ^coord1, Coordinate ^coord2)
		{
			return gcnew SlowCoordinate(coord1->X - coord2->X, coord1->Y - coord2->Y, coord1->Z - coord2->Z);
		}

		SlowCoordinate ^SlowCoordinate::operator - (SlowCoordinate ^coord1, double d)
		{
			return gcnew SlowCoordinate(coord1->X - d, coord1->Y - d, coord1->Z - d);
		}

		SlowCoordinate ^SlowCoordinate::operator - (double d, SlowCoordinate ^coord1)
		{
			return coord1 - d;
		}

		SlowCoordinate ^SlowCoordinate::operator / (SlowCoordinate ^coord1, Coordinate ^coord2)
		{
			return gcnew SlowCoordinate(coord1->X / coord2->X, coord1->Y / coord2->Y, coord1->Z / coord2->Z);
		}

		SlowCoordinate ^SlowCoordinate::operator / (SlowCoordinate ^coord1, double d)
		{
			return gcnew SlowCoordinate(coord1->X / d, coord1->Y / d, coord1->Z / d);
		}

		SlowCoordinate ^SlowCoordinate::operator / (double d, SlowCoordinate ^coord1)
		{
			return coord1 / d;
		}
	}
}
