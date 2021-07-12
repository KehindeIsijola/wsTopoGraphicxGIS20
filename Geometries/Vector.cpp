#include "Vector.h"
#include "ICoordinate.h"
#include "LineSegment.h"
#include "Angle.h"
#include "IMatrixD.h"
#include "Matrix4.h"
#include "IPoint.h"
#include "Point.h"
#include "ILineSegment.h"
#include "IMatrix4.h"
#include "MatrixD.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		Vector::Vector()
		{
		}

		Vector::Vector(Coordinate ^coord)
		{
			X = coord->X;
			Y = coord->Y;
			Z = coord->Z;
			RemoveNan();
		}

		Vector::Vector(ICoordinate ^inPoint)
		{
			X = inPoint->X;
			Y = inPoint->Y;
			Z = inPoint->Z;
		}

		Vector::Vector(LineSegment ^inLineSegment)
		{
			X = inLineSegment->P1->X - inLineSegment->P0->X;
			Y = inLineSegment->P1->Y - inLineSegment->P0->Y;
			Z = inLineSegment->P1->Z - inLineSegment->P0->Z;
		}

		Vector::Vector(Coordinate ^startCoord, Coordinate ^endCoord)
		{
			X = endCoord->X - startCoord->X;
			Y = endCoord->Y - startCoord->Y;
			Z = endCoord->Z - startCoord->Z;
		}

		Vector::Vector(double x1, double y1, double z1, double x2, double y2, double z2)
		{
			X = x2 - x1;
			Y = y2 - y1;
			Z = z2 - z1;
		}

		Vector::Vector(double x, double y, double z)
		{
			X = x;
			Y = y;
			Z = z;
		}

		Vector::Vector(double newMagnitude, Angle theta, Angle phi)
		{
			X = newMagnitude * Angle::Cos(theta) * Angle::Cos(phi);
			Y = newMagnitude * Angle::Sin(theta) * Angle::Cos(phi);
			Z = newMagnitude * Angle::Sin(phi);
		}

		Vector::Vector(double newMagnitude, Angle theta)
		{
			X = newMagnitude * Angle::Cos(theta);
			Y = newMagnitude * Angle::Sin(theta);
			Z = 0;
		}

		Vector::Vector(Vector ^vect)
		{
			X = vect->X;
			Y = vect->Y;
			Z = vect->Z;
		}

		Vector::Vector(IMatrixD ^mat)
		{
			X = mat->Values[0, 0];
			Y = mat->Values[0, 1];
			Z = mat->Values[0, 2];
		}

		void Vector::RemoveNan()
		{
			if (double::IsNaN(X))
			{
				X = 0;
			}
			if (double::IsNaN(Y))
			{
				Y = 0;
			}
			if (double::IsNaN(Z))
			{
				Z = 0;
			}
		}

		double Vector::Length::get()
		{
			return Math::Sqrt((X * X) + (Y * Y) + (Z * Z));
		}

		void Vector::Length::set(double value)
		{
			// preserves the angles, but adjusts the magnitude
			// if existing magnitude is 0, assume X direction.
			double mag = Length;
			if (mag == 0)
			{
				X = value;
				return;
			}
			double ratio = value / mag;
			X = X * ratio;
			Y = Y * ratio;
			Z = Z * ratio;
		}

		double Vector::Length2D::get()
		{
			return Math::Sqrt((X * X) + (Y * Y));
		}

		void Vector::Length2D::set(double value)
		{
			// preserves the angles, but adjusts the magnitude
			// if existing magnitude is 0, assume base.X direction.
			double mag = Length2D;
			if (mag == 0)
			{
				X = value;
				return;
			}
			double ratio = value / mag;
			X = X * ratio;
			Y = Y * ratio;
		}

		double Vector::Phi::get()
		{
			double mag = Length;
			if (mag == 0)
			{
				return 0;
			}
			return Math::Asin(Z / mag);
		}

		void Vector::Phi::set(double value)
		{
			// Preserves the existing magnitude unless it is 0
			double mag = Length;
			if (mag == 0)
			{
				// Create a unit vector in X and Z
				X = Math::Cos(value);
				Z = Math::Sin(value);
				return;
			}
			Z = mag * Math::Sin(value);
			Length2D = mag * Math::Cos(value);
		}

		double Vector::Theta::get()
		{
			double mag = Length2D;
			if (mag == 0)
			{
				return 0;
			}
			double m_Theta = Math::Atan(Coordinate::Y / Coordinate::X);
			if (X < 0)
			{
				m_Theta = Math::PI - m_Theta;
			}
			if (X > 0 && Y < 0)
			{
				// Turn -Pi/2 -> 0 into 3Pi/2 -> 2Pi
				m_Theta = Math::PI * 2 + m_Theta;
			}
			return m_Theta;
		}

		void Vector::Theta::set(double value)
		{
			double mag = Length2D;
			if (mag == 0)
			{
				X = Math::Cos(value);
				Y = Math::Sin(value);
				return;
			}
			X = mag * Math::Cos(value);
			Y = mag * Math::Sin(value);
		}

		Vector ^Vector::Add(Vector ^v)
		{
			return gcnew Vector(X + v->X, Coordinate::Y + v->Y, Coordinate::Z + v->Z);
		}

		double Vector::Norm2()
		{
			return Coordinate::X * Coordinate::X + Coordinate::Y * Coordinate::Y + Coordinate::Z * Coordinate::Z;
		}

		Vector ^Vector::RotateX(double degrees)
		{
			IMatrixD ^m = ToMatrix();
			IMatrixD ^res = m->Multiply(Matrix4::RotationX(degrees));
			return gcnew Vector(res);
		}

		Vector ^Vector::RotateY(double degrees)
		{
			IMatrixD ^m = ToMatrix();
			IMatrixD ^res = m->Multiply(Matrix4::RotationY(degrees));
			return gcnew Vector(res);
		}

		Vector ^Vector::RotateZ(double degrees)
		{
			IMatrixD ^m = ToMatrix();
			IMatrixD ^res = m->Multiply(Matrix4::RotationZ(degrees));
			return gcnew Vector(res);
		}

		IPoint ^Vector::ToPoint()
		{
			return gcnew Point(Coordinate::X, Coordinate::Y, Coordinate::Z);
		}

		ILineSegment ^Vector::ToLineSegment()
		{
			return gcnew LineSegment(gcnew Coordinate(0, 0, 0), ToCoordinate());
		}

		Coordinate ^Vector::ToCoordinate()
		{
			return gcnew Coordinate(Coordinate::X, Coordinate::Y, Coordinate::Z);
		}

		Vector ^Vector::TransformCoordinate(IMatrix4 ^transformMatrix)
		{
			IMatrixD ^m = ToMatrix();
			IMatrixD ^res = m->Multiply(transformMatrix);
			// the output vector will have the coordinates arranged in 
			// columns rather than rows.
			array<double, 2> ^results = res->Values;
			return gcnew Vector(results[0, 0], results[0, 1], results[0, 2]);
		}

		IMatrixD ^Vector::ToMatrix()
		{
			IMatrixD ^mat = gcnew MatrixD(1, 4);
			array<double, 2> ^m = mat->Values;
			m[0, 0] = Coordinate::default[0];
			m[0, 1] = Coordinate::default[1];
			m[0, 2] = Coordinate::default[2];
			m[0, 3] = 1;
			return mat;
		}

		Vector ^Vector::Subtract(Vector ^v)
		{
			return gcnew Vector(Coordinate::X - v->X, Coordinate::Y - v->Y, Coordinate::Z - v->Z);
		}

		void Vector::Normalize()
		{
			// Chris M 2/4/2007
			double length = Math::Sqrt(Math::Pow(Coordinate::X, 2) + Math::Pow(Coordinate::Y, 2) + Math::Pow(Coordinate::Z, 2));
			if (length <= 0)
			{
				return;
			}

			Coordinate::X = Coordinate::X / length;
			Coordinate::Y = Coordinate::Y / length;
			Coordinate::Z = Coordinate::Z / length;
		}

		Vector ^Vector::Cross(Vector ^v)
		{
			Vector ^result = gcnew Vector();
			result->X = (Y * v->Z - Coordinate::Z * v->Y);
			result->Y = (Z * v->X - Coordinate::X * v->Z);
			result->Z = (Coordinate::X * v->Y - Coordinate::Y * v->X);
			return result;
		}

		double Vector::Dot(Vector ^v)
		{
			return Coordinate::X * v->X + Coordinate::Y * v->Y + Coordinate::Z * v->Z;
		}

		bool Vector::Intersects(Vector ^v)
		{
			if ((X == v->X) && (Y == v->Y) && (Z == v->Z))
			{
				return true;
			}
			return false;
		}

		bool Vector::Equals(Vector ^v)
		{
			if ((X == v->X) && (Y == v->Y) && (Z == v->Z))
			{
				return true;
			}
			return false;
		}

		bool Vector::Equals(Object ^Vect)
		{
			if (Vect->GetType() == Vector::typeid)
			{
				Vector ^V = safe_cast<Vector^>(Vect);
				if ((X == V->X) && (Y == V->Y) && (Z == V->Z))
				{
					return true;
				}
				return false;
			}
			return false;
		}

		int Vector::GetHashCode()
		{
			return Coordinate::GetHashCode();
		}

		Vector ^Vector::Multiply(double scalar)
		{
			return gcnew Vector(Coordinate::X * scalar, Coordinate::Y * scalar, Coordinate::Z * scalar);
		}

		Vector ^Vector::Add(Vector ^u, Vector ^v)
		{
			return gcnew Vector(u->X + v->X, u->Y + v->Y, u->Z + v->Z);
		}

		Vector ^Vector::CrossProduct(Vector ^u, Vector ^v)
		{
			Vector ^result = gcnew Vector();
			result->X = (u->Y * v->Z - u->Z * v->Y);
			result->Y = (u->Z * v->X - u->X * v->Z);
			result->Z = (u->X * v->Y - u->Y * v->X);
			return result;
		}

		Vector ^Vector::Divide(Vector ^u, double scalar)
		{
			if (scalar == 0)
			{
				throw gcnew ArgumentException("Divisor cannot be 0.");
			}
			return gcnew Vector(u->X / scalar, u->Y / scalar, u->Z / scalar);
		}

		double Vector::DotProduct(Vector ^u, Vector ^v)
		{
			return (u->X * v->X) + (u->Y * v->Y) + (u->Z * v->Z);
		}

		double Vector::Norm2(Vector ^u)
		{
			double n2 = u->X * u->X + u->Y * u->Y + u->Z * u->Z;
			return n2;
		}

		Vector ^Vector::Multiply(Vector ^u, double scalar)
		{
			return gcnew Vector(u->X * scalar, u->Y * scalar, u->Z * scalar);
		}

		Vector ^Vector::Subtract(Vector ^u, Vector ^v)
		{
			return gcnew Vector(u->X - v->X, u->Y - v->Y, u->Z - v->Z);
		}

		Vector ^Vector::operator + (Vector ^u, Vector ^v)
		{
			return gcnew Vector(u->X + v->X, u->Y + v->Y, u->Z + v->Z);
		}

		bool Vector::operator == (Vector ^u, Vector ^v)
		{
			if (u->X == v->X && u->Y == v->Y && u->Z == v->Z)
			{
				return true;
			}
			return false;
		}

		bool Vector::operator != (Vector ^u, Vector ^v)
		{
			if (u->X == v->X && u->Y == v->Y && u->Z == v->Z)
			{
				return false;
			}
			return true;
		}

		Vector ^Vector::operator ^(Vector ^u, Vector ^v)
		{
			Vector ^result = gcnew Vector();
			result->X = (u->Y * v->Z - u->Z * v->Y);
			result->Y = (u->Z * v->X - u->X * v->Z);
			result->Z = (u->X * v->Y - u->Y * v->X);
			return result;
		}

		double Vector::operator * (Vector ^u, Vector ^v)
		{
			return (u->X * v->X) + (u->Y * v->Y) + (u->Z * v->Z);
		}

		Vector ^Vector::operator * (double scalar, Vector ^v)
		{
			return gcnew Vector(v->X * scalar, v->Y * scalar, v->Z * scalar);
		}

		Vector ^Vector::operator * (Vector ^u, double scalar)
		{
			return gcnew Vector(u->X * scalar, u->Y * scalar, u->Z * scalar);
		}

		Vector ^Vector::operator - (Vector ^u, Vector ^v)
		{
			return gcnew Vector(u->X - v->X, u->Y - v->Y, u->Z - v->Z);
		}
	}
}
