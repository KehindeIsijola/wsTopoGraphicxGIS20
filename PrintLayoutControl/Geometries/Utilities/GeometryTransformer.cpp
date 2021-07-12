#include "GeometryTransformer.h"
#include "../IGeometry.h"
#include "../GeometryFactory.h"
#include "../IPoint.h"
#include "../Point.h"
#include "../IMultiPoint.h"
#include "../ILinearRing.h"
#include "../LinearRing.h"
#include "../ILineString.h"
#include "../LineString.h"
#include "../IMultiLineString.h"
#include "../IPolygon.h"
#include "../Polygon.h"
#include "../IMultiPolygon.h"
#include "../IGeometryCollection.h"
#include "../ICoordinateSequence.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		namespace Utilities
		{

			IGeometry ^GeometryTransformer::InputGeometry::get()
			{
				return _inputGeom;
			}

			IGeometry ^GeometryTransformer::Transform(IGeometry ^anInputGeom)
			{
				_inputGeom = anInputGeom;
				//this.factory = anInputGeom.Factory;
				if (dynamic_cast<IPoint^>(anInputGeom) != nullptr)
				{
					return TransformPoint(safe_cast<Point^>(anInputGeom));
				}
				if (dynamic_cast<IMultiPoint^>(anInputGeom) != nullptr)
				{
					return TransformMultiPoint(safe_cast<IMultiPoint^>(anInputGeom));
				}
				if (dynamic_cast<ILinearRing^>(anInputGeom) != nullptr)
				{
					return TransformLineString(safe_cast<LinearRing^>(anInputGeom));
				}
				if (dynamic_cast<ILineString^>(anInputGeom) != nullptr)
				{
					return TransformLineString(safe_cast<LineString^>(anInputGeom));
				}
				if (dynamic_cast<IMultiLineString^>(anInputGeom) != nullptr)
				{
					return TransformMultiLineString(safe_cast<IMultiLineString^>(anInputGeom));
				}
				if (dynamic_cast<IPolygon^>(anInputGeom) != nullptr)
				{
					return TransformPolygon(safe_cast<Polygon^>(anInputGeom), nullptr);
				}
				if (dynamic_cast<IMultiPolygon^>(anInputGeom) != nullptr)
				{
					return TransformMultiPolygon(safe_cast<IMultiPolygon^>(anInputGeom));
				}
				if (dynamic_cast<IGeometryCollection^>(anInputGeom) != nullptr)
				{
					return TransformGeometryCollection(safe_cast<IGeometryCollection^>(anInputGeom), nullptr);
				}
				throw gcnew ArgumentException("Unknown Geometry subtype: " + anInputGeom->GeometryType);
			}

			ICoordinateSequence ^GeometryTransformer::CreateCoordinateSequence(array<Coordinate^> ^coords)
			{
				return _factory->CoordinateSequenceFactory->Create(coords);
			}

			IList<Coordinate^> ^GeometryTransformer::Copy(IList<Coordinate^> ^seq)
			{
				return seq->CloneList();
			}

			IList<Coordinate^> ^GeometryTransformer::TransformCoordinates(IList<Coordinate^> ^coords, IGeometry ^parent)
			{
				return Copy(coords);
			}

			IGeometry ^GeometryTransformer::TransformPoint(IPoint ^geom)
			{
				return _factory->CreatePoint(TransformCoordinates(geom->Coordinates, geom)[0]);
			}

			IGeometry ^GeometryTransformer::TransformMultiPoint(IMultiPoint ^geom)
			{
				ArrayList ^transGeomList = gcnew ArrayList();
				for (int i = 0; i < geom->NumGeometries; i++)
				{
					IGeometry ^transformGeom = TransformPoint(safe_cast<Point^>(geom->GetGeometryN(i)));
					if (transformGeom == nullptr)
					{
						continue;
					}
					if (transformGeom->IsEmpty)
					{
						continue;
					}
					transGeomList->Add(transformGeom);
				}
				return _factory->BuildGeometry(transGeomList);
			}

			IGeometry ^GeometryTransformer::TransformLinearRing(ILinearRing ^geom)
			{
				IList<Coordinate^> ^seq = TransformCoordinates(geom->Coordinates, geom);
				int seqSize = seq->Count;
				// ensure a valid LinearRing
				if (seqSize > 0 && seqSize < 4 && !PreserveType)
				{
					return _factory->CreateLineString(seq);
				}
				return _factory->CreateLinearRing(seq);

			}

			IGeometry ^GeometryTransformer::TransformLineString(ILineString ^geom)
			{
				// should check for 1-point sequences and downgrade them to points
				return _factory->CreateLineString(TransformCoordinates(geom->Coordinates, geom));
			}

			IGeometry ^GeometryTransformer::TransformMultiLineString(IMultiLineString ^geom)
			{
				ArrayList ^transGeomList = gcnew ArrayList();
				for (int i = 0; i < geom->NumGeometries; i++)
				{
					IGeometry ^transformGeom = TransformLineString(safe_cast<ILineString^>(geom->GetGeometryN(i)));
					if (transformGeom == nullptr)
					{
						continue;
					}
					if (transformGeom->IsEmpty)
					{
						continue;
					}
					transGeomList->Add(transformGeom);
				}
				return _factory->BuildGeometry(transGeomList);
			}

			IGeometry ^GeometryTransformer::TransformPolygon(IPolygon ^geom, IGeometry ^parent)
			{
				bool isAllValidLinearRings = true;
				IGeometry ^shell = TransformLinearRing(geom->Shell);

				if (shell == nullptr || !(dynamic_cast<LinearRing^>(shell) != nullptr) || shell->IsEmpty)
				{
					isAllValidLinearRings = false;
				}

				ArrayList ^holes = gcnew ArrayList();
				for (int i = 0; i < geom->NumHoles; i++)
				{
					IGeometry ^hole = TransformLinearRing(safe_cast<ILinearRing^>(geom->GetInteriorRingN(i)));
					if (hole == nullptr || hole->IsEmpty)
					{
						continue;
					}
					if (!(dynamic_cast<LinearRing^>(hole) != nullptr))
					{
						isAllValidLinearRings = false;
					}
					holes->Add(hole);
				}

				if (isAllValidLinearRings)
				{
					return _factory->CreatePolygon(safe_cast<ILinearRing^>(shell), safe_cast<array<ILinearRing^>^>(holes->ToArray(ILinearRing::typeid)));
				}
				ArrayList ^components = gcnew ArrayList();
				if (shell != nullptr)
				{
					components->Add(shell);
				}
				for each (Object ^hole in holes)
				{
					components->Add(hole);
				}
				return _factory->BuildGeometry(components);
			}

			IGeometry ^GeometryTransformer::TransformMultiPolygon(IMultiPolygon ^geom)
			{
				ArrayList ^transGeomList = gcnew ArrayList();
				for (int i = 0; i < geom->NumGeometries; i++)
				{
					IGeometry ^transformGeom = TransformPolygon(safe_cast<Polygon^>(geom->GetGeometryN(i)), geom);
					if (transformGeom == nullptr)
					{
						continue;
					}
					if (transformGeom->IsEmpty)
					{
						continue;
					}
					transGeomList->Add(transformGeom);
				}
				return _factory->BuildGeometry(transGeomList);
			}

			IGeometry ^GeometryTransformer::TransformGeometryCollection(IGeometryCollection ^geom, IGeometry ^parent)
			{
				ArrayList ^transGeomList = gcnew ArrayList();
				for (int i = 0; i < geom->NumGeometries; i++)
				{
					IGeometry ^transformGeom = Transform(geom->GetGeometryN(i));
					if (transformGeom == nullptr)
					{
						continue;
					}
					if (PruneEmptyGeometry && transformGeom->IsEmpty)
					{
						continue;
					}
					transGeomList->Add(transformGeom);
				}
				return _factory->CreateGeometryCollection(GeometryFactory::ToGeometryArray(transGeomList));
			}
		}
	}
}
