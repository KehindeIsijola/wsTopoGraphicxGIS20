using namespace System;

#include "DouglasPeuckerSimplifier.h"
#include "DouglasPeuckerLineSimplifier.h"

using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
using namespace MapWindow::Geometries::Utilities;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Simplify
			{

				IGeometry ^DouglasPeuckerSimplifier::Simplify(Geometry ^geom, double distanceTolerance)
				{
					DouglasPeuckerSimplifier ^tss = gcnew DouglasPeuckerSimplifier(geom);
					tss->DistanceTolerance = distanceTolerance;
					return tss->GetResultGeometry();
				}

				DouglasPeuckerSimplifier::DouglasPeuckerSimplifier(Geometry ^inputGeom)
				{
					_inputGeom = inputGeom;
				}

				double DouglasPeuckerSimplifier::DistanceTolerance::get()
				{
					return _distanceTolerance;
				}

				void DouglasPeuckerSimplifier::DistanceTolerance::set(double value)
				{
					_distanceTolerance = value;
				}

				IGeometry ^DouglasPeuckerSimplifier::GetResultGeometry()
				{
					return (gcnew DPTransformer(this))->Transform(_inputGeom);
				}

				DouglasPeuckerSimplifier::DPTransformer::DPTransformer(DouglasPeuckerSimplifier ^container)
				{
					_container = container;
				}

				IList<Coordinate^> ^DouglasPeuckerSimplifier::DPTransformer::TransformCoordinates(IList<Coordinate^> ^coords, IGeometry ^parent)
				{
					return DouglasPeuckerLineSimplifier::Simplify(coords, _container->DistanceTolerance);

				}

				IGeometry ^DouglasPeuckerSimplifier::DPTransformer::TransformPolygon(IPolygon ^geom, IGeometry ^parent)
				{
					IGeometry ^roughGeom = GeometryTransformer::TransformPolygon(geom, parent);
					// don't try and correct if the parent is going to do this
					if (dynamic_cast<MultiPolygon^>(parent) != nullptr)
					{
						return roughGeom;
					}
					return CreateValidArea(roughGeom);
				}

				IGeometry ^DouglasPeuckerSimplifier::DPTransformer::TransformMultiPolygon(IMultiPolygon ^geom)
				{
					IGeometry ^roughGeom = GeometryTransformer::TransformMultiPolygon(geom);
					return CreateValidArea(roughGeom);
				}

				IGeometry ^DouglasPeuckerSimplifier::DPTransformer::CreateValidArea(IGeometry ^roughAreaGeom)
				{
					return roughAreaGeom->Buffer(0.0);
				}
			}
		}
	}
}
