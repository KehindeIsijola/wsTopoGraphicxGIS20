#include "Transform.h"
#include "../ProjectionInfo.h"
#include "TransformManager.h"
#include "Factors.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		void Transform::Init(ProjectionInfo ^proj)
		{
			// Setup protected values common to all the projections that inherit from this projection
			Es = proj->GeographicInfo->Datum->Spheroid->EccentricitySquared();
			if (proj->LatitudeOfOrigin.HasValue)
			{
				Phi0 = proj->GetPhi0();
			}
			if (proj->CentralMeridian.HasValue)
			{
				Lam0 = proj->GetLam0();
			}
			if (proj->FalseEasting.HasValue)
			{
				X0 = proj->FalseEasting.Value;
			}
			if (proj->FalseNorthing.HasValue)
			{
				Y0 = proj->FalseNorthing.Value;
			}
			K0 = proj->ScaleFactor;
			A = proj->GeographicInfo->Datum->Spheroid->EquatorialRadius;
			E = proj->GeographicInfo->Datum->Spheroid->Eccentricity();
			Ra = 1 / A;
			OneEs = 1 - Es;
			ROneEs = 1 / OneEs;
			ToMeter = 1;
			FromMeter = 1;
			//_datumParams = proj.GeographicInfo.Datum.ToWGS84;
			if (proj->Unit != nullptr)
			{
				ToMeter = proj->Unit->Meters;
				FromMeter = 1 / proj->Unit->Meters;
			}


			if (Es != 0)
			{
				IsElliptical = true;
			}
			OnInit(proj);
		}

		ITransform ^Transform::FromKnownTransform(KnownTransforms value)
		{
			String ^name = value.ToString();
			for each (ITransform ^transform in TransformManager::DefaultTransformManager->Transforms)
			{
				if (transform->Name == name)
				{
					return transform->Copy();
				}
			}
			return nullptr;
		}

		void Transform::Forward(array<array<double>^> ^points, int startIndex, int numPoints)
		{
			for (int i = startIndex; i < numPoints; i++)
			{
				points[i] = Forward(points[i]);
			}
		}

		void Transform::Inverse(array<array<double>^> ^points, int startIndex, int numPoints)
		{
			for (int i = startIndex; i < numPoints; i++)
			{
				points[i] = Inverse(points[i]);
			}

		}

		array<double> ^Transform::Forward(array<double> ^lp)
		{
			array<double> ^xy = gcnew array<double>(lp->Length);
			for (int i = 2; i < lp->Length; i++)
			{
				// Copy any other values in the vertices like z values or whatever.
				xy[i] = lp[i];
			}

			OnForward(lp, xy);

			return xy;
		}

		array<double> ^Transform::Inverse(array<double> ^xy)
		{
			array<double> ^lp = gcnew array<double>(xy->Length);
			for (int i = 2; i < xy->Length; i++)
			{
				// Copy any other values in the vertices like z values or whatever.
				lp[i] = xy[i];
			}

			OnInverse(xy, lp);

			return lp;
		}

		void Transform::Special(array<double> ^lp, ProjectionInfo ^p, Factors ^fac)
		{
			OnSpecial(lp, p, fac);
		}

		void Transform::OnSpecial(array<double> ^lp, ProjectionInfo ^p, Factors ^fac)
		{
			// some projections support this as part of a process routine,
			// this will not affect forward or inverse transforms

		}

		String ^Transform::Name::get()
		{
			return _esriName;
		}

		void Transform::Name::set(String ^value)
		{
			_esriName = value;
		}

		String ^Transform::Proj4Name::get()
		{
			return _proj4Name;
		}

		void Transform::Proj4Name::set(String ^value)
		{
			_proj4Name = value;
		}

		array<String^> ^Transform::Proj4Aliases::get()
		{
			return _proj4Aliases;
		}

		void Transform::Proj4Aliases::set(array<String^> ^value)
		{
			_proj4Aliases = value;
		}

		void Transform::OnInit(ProjectionInfo ^projInfo)
		{

		}

		void Transform::OnForward(array<double> ^lp, array<double> ^xy)
		{

		}

		void Transform::OnInverse(array<double> ^xy, array<double> ^lp)
		{

		}

		Object ^Transform::Clone()
		{
			Transform ^copy = dynamic_cast<Transform^>(MemberwiseClone());
			return copy;
		}

		void Transform::OnCopy(Transform ^duplicate)
		{

		}
	}
}
