#include "FloatVector3.h"
#include "CoordinateF.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		FloatVector3::FloatVector3(CoordinateF ^coord)
		{
			X = coord->X;
			Y = coord->Y;
			Z = coord->Z;
		}

		FloatVector3::FloatVector3(float xValue, float yValue, float zValue)
		{
			X = xValue;
			Y = yValue;
			Z = zValue;
		}

		FloatVector3::FloatVector3(Coordinate ^coord)
		{
			X = Convert::ToSingle(coord->X);
			Y = Convert::ToSingle(coord->Y);
			Z = Convert::ToSingle(coord->Z);
		}

		bool FloatVector3::Equals(Object ^obj)
		{
			if (dynamic_cast<FloatVector3>(obj) != nullptr)
			{
				FloatVector3 fv = safe_cast<FloatVector3>(obj);
				if (fv.X == X && fv.Y == Y && fv.Z == Z)
				{
					return true;
				}
			}
			return false;
		}

		int FloatVector3::GetHashCode()
		{
			return __super::GetHashCode();
		}

		FloatVector3 FloatVector3::Add(FloatVector3 lhs, FloatVector3 rhs)
		{
			return FloatVector3(lhs.X + rhs.X, lhs.Y + rhs.Y, lhs.Z + rhs.Z);
		}

		void FloatVector3::Add(FloatVector3 vector)
		{
			X += vector.X;
			Y += vector.Y;
			Z += vector.Z;
		}

		FloatVector3 FloatVector3::Subtract(FloatVector3 lhs, FloatVector3 rhs)
		{
			return FloatVector3(lhs.X - rhs.X, lhs.Y - rhs.Y, lhs.Z - rhs.Z);
		}

		void FloatVector3::Subtract(FloatVector3 vector)
		{
			X -= vector.X;
			Y -= vector.Y;
			Z -= vector.Z;
		}

		FloatVector3 FloatVector3::CrossProduct(FloatVector3 lhs, FloatVector3 rhs)
		{
			FloatVector3 result = FloatVector3();
			result.X = (lhs.Y * rhs.Z - lhs.Z * rhs.Y);
			result.Y = (lhs.Z * rhs.X - lhs.X * rhs.Z);
			result.Z = (lhs.X * rhs.Y - lhs.Y * rhs.X);
			return result;
		}

		float FloatVector3::Dot(FloatVector3 lhs, FloatVector3 rhs)
		{
			return lhs.X * rhs.X + lhs.Y * rhs.Y + lhs.Z * rhs.Z;
		}

		FloatVector3 FloatVector3::Multiply(FloatVector3 source, float scalar)
		{
			return FloatVector3(source.X * scalar, source.Y * scalar, source.Z * scalar);
		}

		void FloatVector3::Multiply(float scalar)
		{
			X *= scalar;
			Y *= scalar;
			Z *= scalar;
		}

		void FloatVector3::Normalize()
		{
			float length = Length;
			X = X / length;
			Y = Y / length;
			Z = Z / length;
		}

		float FloatVector3::Length::get()
		{
			return Convert::ToSingle(Math::Sqrt(X * X + Y * Y + Z * Z));
		}

		float FloatVector3::LengthSq::get()
		{
			return Convert::ToSingle(X * X + Y * Y + Z * Z);
		}

		FloatVector3 FloatVector3::operator + (FloatVector3 lhs, FloatVector3 rhs)
		{
			FloatVector3 result;
			result.X = lhs.X + rhs.X;
			result.Y = lhs.Y + rhs.Y;
			result.Z = lhs.Z + rhs.Z;
			return result;
		}

		bool FloatVector3::operator == (FloatVector3 lhs, FloatVector3 rhs)
		{
			if (lhs.X == rhs.X && lhs.Y == rhs.Y && lhs.Z == rhs.Z)
			{
				return true;
			}
			return false;
		}

		bool FloatVector3::operator != (FloatVector3 lhs, FloatVector3 rhs)
		{
			if (lhs.X == rhs.X && lhs.Y == rhs.Y && lhs.Z == rhs.Z)
			{
				return false;
			}
			return true;
		}

		FloatVector3 FloatVector3::operator ^(FloatVector3 lhs, FloatVector3 rhs)
		{
			FloatVector3 Result = FloatVector3();
			Result.X = (lhs.Y * rhs.Z - lhs.Z * rhs.Y);
			Result.Y = (lhs.Z * rhs.X - lhs.X * rhs.Z);
			Result.Z = (lhs.X * rhs.Y - lhs.Y * rhs.X);
			return Result;
		}

		FloatVector3 FloatVector3::operator / (FloatVector3 lhs, FloatVector3 rhs)
		{
			FloatVector3 result = FloatVector3();
			if (rhs.X > 0)
			{
				result.X = lhs.X / rhs.X;
			}
			if (rhs.Y > 0)
			{
				result.Y = lhs.Y / rhs.Y;
			}
			if (rhs.Z > 0)
			{
				result.Z = lhs.Z / rhs.Z;
			}
			return result;
		}

		FloatVector3 FloatVector3::operator / (FloatVector3 lhs, float Scalar)
		{
			FloatVector3 result;
			if (Scalar == 0)
			{
				throw gcnew ArgumentException("Divisor cannot be 0.");
			}
			result.X = lhs.X / Scalar;
			result.Y = lhs.Y / Scalar;
			result.Z = lhs.Z / Scalar;
			return result;
		}

		float FloatVector3::operator * (FloatVector3 lhs, FloatVector3 rhs)
		{
			return (lhs.X * rhs.X) + (lhs.Y * rhs.Y) + (lhs.Z * rhs.Z);
		}

		FloatVector3 FloatVector3::operator * (float Scalar, FloatVector3 rhs)
		{
			FloatVector3 result;
			result.X = Scalar * rhs.X;
			result.Y = Scalar * rhs.Y;
			result.Z = Scalar * rhs.Z;
			return result;
		}

		FloatVector3 FloatVector3::operator * (FloatVector3 lhs, float Scalar)
		{
			FloatVector3 result;
			result.X = lhs.X * Scalar;
			result.Y = lhs.Y * Scalar;
			result.Z = lhs.Z * Scalar;
			return result;
		}

		FloatVector3 FloatVector3::operator - (FloatVector3 lhs, FloatVector3 rhs)
		{
			FloatVector3 result;
			result.X = lhs.X - rhs.X;
			result.Y = lhs.Y - rhs.Y;
			result.Z = lhs.Z - rhs.Z;
			return result;
		}
	}
}
