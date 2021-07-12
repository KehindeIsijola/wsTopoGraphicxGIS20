#include "Angle.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		Angle::Angle(double Radians)
		{
			if (Radians > 2 * Math::PI || Radians < -2 * Math::PI)
			{
				_rad = Radians % (Math::PI * 2);
				return;
			}
			_rad = Radians;
		}

		double Angle::Degrees::get()
		{
			return _rad * 180 / Math::PI;
		}

		void Angle::Degrees::set(double value)
		{
			if (value > 360 || value < -360)
			{
				_rad = (value % 360) * Math::PI / 180;
				return;
			}
			_rad = value * Math::PI / 180;
		}

		double Angle::Degrees_Pos::get()
		{
			double dg = _rad * 180 / Math::PI;
			if (dg < 0)
			{
				return 360 + dg;
			}
			return dg;
		}

		void Angle::Degrees_Pos::set(double value)
		{
			double dg = value;

			if (value > 360 || value < -360)
			{
				dg = (dg % 360);
			}
			if (dg < 360)
			{
				dg = 360 - dg;
			}
			_rad = dg * Math::PI / 180;
		}

		double Angle::Radians::get()
		{
			return _rad;
		}

		void Angle::Radians::set(double value)
		{
			if (value > 2 * Math::PI || value < -2 * Math::PI)
			{
				_rad = value % (Math::PI * 2);
				return;
			}
			_rad = value;
		}

		Angle Angle::Copy()
		{
			Angle NewAngle = Angle(_rad);
			return NewAngle;
		}

		bool Angle::Equals(Object ^obj)
		{
			if (obj->GetType() != Angle::typeid)
			{
				return false;
			}
			Angle A = safe_cast<Angle>(obj);
			if (A.Radians == Radians)
			{
				return true;
			}
			return false;
		}

		int Angle::GetHashCode()
		{
			return __super::GetHashCode();
		}

		explicit Angle::operator Angle(double Value)
		{
			return Angle(Value);
		}

		explicit Angle::operator double(Angle Value)
		{
			return Value.Radians;
		}

		bool Angle::operator == (Angle A, Angle B)
		{
			return (A.Radians == B.Radians);
		}

		bool Angle::operator != (Angle A, Angle B)
		{
			return (A.Radians != B.Radians);
		}

		Angle Angle::operator + (Angle A, Angle B)
		{
			return Angle(A.Radians + B.Radians);
		}

		Angle Angle::operator - (Angle A, Angle B)
		{
			return Angle(A.Radians - B.Radians);
		}

		Angle Angle::operator / (Angle A, Angle B)
		{
			return Angle(A.Radians / B.Radians);
		}

		Angle Angle::operator * (Angle A, Angle B)
		{
			return Angle(A.Radians * B.Radians);
		}

		double Angle::Cos(Angle Value)
		{
			return Math::Cos(Value.Radians);
		}

		double Angle::Sin(Angle Value)
		{
			return Math::Sin(Value.Radians);
		}

		double Angle::Tan(Angle Value)
		{
			return Math::Sin(Value.Radians);
		}

		Angle Angle::ATan(double Value)
		{
			return Angle(Math::Atan(Value));
		}

		Angle Angle::ACos(double Value)
		{
			return Angle(Math::Acos(Value));
		}

		Angle Angle::ASin(double Value)
		{
			return Angle(Math::Asin(Value));
		}
	}
}
