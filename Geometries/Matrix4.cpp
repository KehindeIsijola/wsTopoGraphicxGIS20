#include "Matrix4.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		Matrix4::Matrix4() : MatrixD(4)
		{
			Values[0, 0] = 1;
			Values[1, 1] = 1;
			Values[2, 2] = 1;
			Values[3, 3] = 1;
		}

		IMatrix4 ^Matrix4::RotateX(double degrees)
		{
			Matrix4 ^rot = RotationX(degrees);
			return dynamic_cast<IMatrix4^>(Multiply(rot));
		}

		IMatrix4 ^Matrix4::RotateY(double degrees)
		{
			Matrix4 ^rot = RotationY(degrees);
			return dynamic_cast<IMatrix4^>(Multiply(rot));
		}

		IMatrix4 ^Matrix4::RotateZ(double degrees)
		{
			Matrix4 ^rot = RotationZ(degrees);
			return dynamic_cast<IMatrix4^>(Multiply(rot));
		}

		IMatrix4 ^Matrix4::Translate(double x, double y, double z)
		{
			Matrix4 ^tran = Translation(x, y, z);
			return dynamic_cast<IMatrix4^>(Multiply(tran));
		}

		Matrix4 ^Matrix4::Identity::get()
		{
			return gcnew Matrix4();
		}

		Matrix4 ^Matrix4::RotationX(double degrees)
		{
			Matrix4 ^result = gcnew Matrix4();
			double rad = degrees * Math::PI / 180;
			array<double, 2> ^vals = result->Values;
			vals[1, 1] = Math::Cos(rad);
			vals[2, 1] = -Math::Sin(rad);
			vals[1, 2] = Math::Sin(rad);
			vals[2, 2] = Math::Cos(rad);
			return result;
		}

		Matrix4 ^Matrix4::RotationY(double degrees)
		{
			Matrix4 ^result = gcnew Matrix4();
			double rad = degrees * Math::PI / 180;
			array<double, 2> ^vals = result->Values;
			vals[0, 0] = Math::Cos(rad);
			vals[0, 2] = -Math::Sin(rad);
			vals[2, 0] = Math::Sin(rad);
			vals[2, 2] = Math::Cos(rad);
			return result;
		}

		Matrix4 ^Matrix4::RotationZ(double degrees)
		{
			Matrix4 ^result = gcnew Matrix4();
			double rad = degrees * Math::PI / 180;
			array<double, 2> ^vals = result->Values;
			vals[0, 0] = Math::Cos(rad);
			vals[0, 1] = -Math::Sin(rad);
			vals[1, 0] = Math::Sin(rad);
			vals[1, 1] = Math::Cos(rad);
			return result;
		}

		Matrix4 ^Matrix4::Translation(double x, double y, double z)
		{
			Matrix4 ^result = gcnew Matrix4();
			array<double, 2> ^vals = result->Values;
			vals[3, 0] = x;
			vals[3, 1] = y;
			vals[3, 2] = z;
			return result;
		}
	}
}
