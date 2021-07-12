#include "Vector2.h"

using namespace System;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{

		Vector2::Vector2(... array<double> ^x)
		{
			X = x[0];
			Y = x[1];
		}

		double Vector2::SquaredLength::get()
		{
			return *this * *this;
		}

		Coordinate ^Vector2::ToCoordinate()
		{
			return gcnew Coordinate(X, Y);
		}

		bool Vector2::ContainsNan()
		{
			if (double::IsNaN(X))
			{
				return true;
			}
			if (double::IsNaN(Y))
			{
				return true;
			}
			return false;
		}

		String ^Vector2::ToString()
		{
			return "(" + X + "," + Y + ")";
		}

		bool Vector2::Equals(Object ^obj)
		{

			Vector2 b = safe_cast<Vector2>(obj);
			return TolerantEqual(X, b.X) && TolerantEqual(Y, b.Y);
		}

		double Vector2::Distance(Vector2 other)
		{
			double dx = X - other.X;
			double dy = Y - other.Y;
			return Math::Sqrt(dx * dx + dy * dy);
		}

		bool Vector2::TolerantEqual(double a, double b)
		{

			// both being NaN counts as equal
			if (double::IsNaN(a) && double::IsNaN(b))
			{
				return true;
			}

			// If one is NaN but the other isn't, then the vector is not equal
			if (double::IsNaN(a) || double::IsNaN(b))
			{
				return false;
			}

			// Allow the default, operating system controlled equality check for two doubles
			if (Tolerance == 0)
			{
				return a == b;
			}

			// If a tolerance has been specified, check equality using that tolerance level.
			return Math::Abs(a - b) <= Tolerance;

		}

		int Vector2::GetHashCode()
		{
			return X.GetHashCode() * Y.GetHashCode();
		}

		double Vector2::operator * (Vector2 a, Vector2 b)
		{
			return a.X * b.X + a.Y * b.Y;
		}

		bool Vector2::operator == (Vector2 a, Vector2 b)
		{
			return a.Equals(b);
		}

		bool Vector2::operator != (Vector2 a, Vector2 b)
		{
			return !a.Equals(b);
		}

		Vector2 Vector2::operator + (Vector2 a, Vector2 b)
		{
			return Vector2(a.X + b.X, a.Y + b.Y);
		}

		Vector2 Vector2::operator - (Vector2 a, Vector2 b)
		{
			return Vector2(a.X - b.X, a.Y - b.Y);
		}

		Vector2 Vector2::operator * (Vector2 a, double scale)
		{
			return Vector2(a.X * scale, a.Y * scale);
		}

		Vector2 Vector2::operator * (double scale, Vector2 a)
		{
			return Vector2(a.X * scale, a.Y * scale);
		}
	}
}
