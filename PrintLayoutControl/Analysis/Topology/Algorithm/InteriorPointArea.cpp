using namespace System;

#include "InteriorPointArea.h"

using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Algorithm
			{

				double InteriorPointArea::Avg(double a, double b)
				{
					return (a + b) / 2.0;
				}

				InteriorPointArea::InteriorPointArea(IGeometry ^g)
				{
					_factory = g->Factory;
					Add(g);
				}

				Coordinate ^InteriorPointArea::InteriorPoint::get()
				{
					return _interiorPoint;
				}

				void InteriorPointArea::Add(IGeometry ^geom)
				{
					if (dynamic_cast<IPolygon^>(geom) != nullptr)
					{
						AddPolygon(geom);
					}
					else if (dynamic_cast<IGeometryCollection^>(geom) != nullptr)
					{
						IGeometryCollection ^gc = safe_cast<IGeometryCollection^>(geom);
						for each (IGeometry ^geometry in gc->Geometries)
						{
							Add(geometry);
						}
					}
				}

				void InteriorPointArea::AddPolygon(IGeometry ^geometry)
				{
					ILineString ^bisector = HorizontalBisector(geometry);

					IGeometry ^intersections = bisector->Intersection(geometry);
					IGeometry ^widestIntersection = WidestGeometry(intersections);

					double width = widestIntersection->EnvelopeInternal->Width;
					if (_interiorPoint->IsEmpty() || width > _maxWidth)
					{
						_interiorPoint = Centre(widestIntersection->EnvelopeInternal);
						_maxWidth = width;
					}
				}

				IGeometry ^InteriorPointArea::WidestGeometry(IGeometry ^geometry)
				{
					if (!(dynamic_cast<GeometryCollection^>(geometry) != nullptr))
					{
						return geometry;
					}
					return WidestGeometry(safe_cast<GeometryCollection^>(geometry));
				}

				IGeometry ^InteriorPointArea::WidestGeometry(IGeometryCollection ^gc)
				{
					if (gc->IsEmpty)
					{
						return gc;
					}

					IGeometry ^widestGeometry = gc->GetGeometryN(0);
					for (int i = 1; i < gc->NumGeometries; i++) //Start at 1
					{
						if (gc->GetGeometryN(i).EnvelopeInternal->Width > widestGeometry->EnvelopeInternal->Width)
						{
							widestGeometry = gc->GetGeometryN(i);
						}
					}
					return widestGeometry;
				}

				ILineString ^InteriorPointArea::HorizontalBisector(IGeometry ^geometry)
				{
					IEnvelope ^envelope = geometry->EnvelopeInternal;

					// Assert: for areas, minx <> maxx
					double avgY = Avg(envelope->Minimum.Y, envelope->Maximum.Y);
					return _factory->CreateLineString(gcnew array<Coordinate^>
					{
						gcnew Coordinate(envelope->Minimum.X, avgY),
						gcnew Coordinate(envelope->Maximum.X, avgY)
					});
				}

				Coordinate ^InteriorPointArea::Centre(IEnvelope ^envelope)
				{
					return gcnew Coordinate(Avg(envelope->Minimum.X, envelope->Maximum.X), Avg(envelope->Minimum.Y, envelope->Maximum.Y));
				}
			}
		}
	}
}
