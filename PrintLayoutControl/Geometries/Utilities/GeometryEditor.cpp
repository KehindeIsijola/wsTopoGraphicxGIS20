using namespace System;

#include "GeometryEditor.h"
#include "../IGeometryFactory.h"
#include "../IGeometry.h"
#include "../GeometryCollection.h"
#include "../Polygon.h"
#include "../Point.h"
#include "../LineString.h"
#include "../IPolygon.h"
#include "../LinearRing.h"
#include "../IGeometryCollection.h"
#include "../MultiPoint.h"
#include "../MultiLineString.h"
#include "../MultiPolygon.h"
#include "../Geometry.h"

using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Analysis::Topology::Utilities;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		namespace Utilities
		{

			GeometryEditor::GeometryEditor()
			{
			}

			GeometryEditor::GeometryEditor(IGeometryFactory ^factory)
			{
				this->factory = factory;
			}

			IGeometry ^GeometryEditor::Edit(IGeometry ^geometry, GeometryEditorOperation ^operation)
			{
				// if client did not supply a GeometryFactory, use the one from the input Geometry
				if (factory == nullptr)
				{
					factory = geometry->Factory;
				}
				if (dynamic_cast<GeometryCollection^>(geometry) != nullptr)
				{
					return EditGeometryCollection(geometry, operation);
				}
				if (dynamic_cast<Polygon^>(geometry) != nullptr)
				{
					return EditPolygon(geometry, operation);
				}
				if (dynamic_cast<Point^>(geometry) != nullptr)
				{
					return operation->Edit(geometry, factory);
				}
				if (dynamic_cast<LineString^>(geometry) != nullptr)
				{
					return operation->Edit(geometry, factory);
				}
				Assert::ShouldNeverReachHere("Unsupported Geometry classes should be caught in the GeometryEditorOperation.");
				return nullptr;
			}

			IPolygon ^GeometryEditor::EditPolygon(IGeometry ^polygon, GeometryEditorOperation ^operation)
			{
				Polygon ^newPolygon = safe_cast<Polygon^>(operation->Edit(polygon, factory));
				if (newPolygon->IsEmpty)
				{
					//RemoveSelectedPlugIn relies on this behaviour. [Jon Aquino]
					return newPolygon;
				}

				LinearRing ^shell = safe_cast<LinearRing^>(Edit(newPolygon->Shell, operation));
				if (shell->IsEmpty)
				{
					//RemoveSelectedPlugIn relies on this behaviour. [Jon Aquino]
					return factory->CreatePolygon(nullptr, nullptr);
				}

				ArrayList ^holes = gcnew ArrayList();
				for (int i = 0; i < newPolygon->NumHoles; i++)
				{
					LinearRing ^hole = safe_cast<LinearRing^>(Edit(newPolygon->GetInteriorRingN(i), operation));
					if (hole->IsEmpty)
					{
						continue;
					}
					holes->Add(hole);
				}

				return factory->CreatePolygon(shell, safe_cast<array<LinearRing^>^>(holes->ToArray(LinearRing::typeid)));
			}

			IGeometryCollection ^GeometryEditor::EditGeometryCollection(IGeometry ^collection, GeometryEditorOperation ^operation)
			{
				GeometryCollection ^newCollection = safe_cast<GeometryCollection^>(operation->Edit(collection, factory));
				ArrayList ^geometries = gcnew ArrayList();
				for (int i = 0; i < newCollection->NumGeometries; i++)
				{
					IGeometry ^geometry = Edit(newCollection->GetGeometryN(i), operation);
					if (geometry->IsEmpty)
					{
						continue;
					}
					geometries->Add(geometry);
				}

				if (dynamic_cast<MultiPoint^>(newCollection) != nullptr)
				{
					return factory->CreateMultiPoint(safe_cast<array<Point^>^>(geometries->ToArray(Point::typeid)));
				}

				if (dynamic_cast<MultiLineString^>(newCollection) != nullptr)
				{
					return factory->CreateMultiLineString(safe_cast<array<LineString^>^>(geometries->ToArray(LineString::typeid)));
				}

				if (dynamic_cast<MultiPolygon^>(newCollection) != nullptr)
				{
					return factory->CreateMultiPolygon(safe_cast<array<Polygon^>^>(geometries->ToArray(Polygon::typeid)));
				}

				return factory->CreateGeometryCollection(safe_cast<array<Geometry^>^>(geometries->ToArray(Geometry::typeid)));
			}

			IGeometry ^GeometryEditor::CoordinateOperation::Edit(IGeometry ^geometry, IGeometryFactory ^factory)
			{
				if (dynamic_cast<LinearRing^>(geometry) != nullptr)
				{
					return factory->CreateLinearRing(Edit(geometry->Coordinates, geometry));
				}

				if (dynamic_cast<LineString^>(geometry) != nullptr)
				{
					return factory->CreateLineString(Edit(geometry->Coordinates, geometry));
				}

				if (dynamic_cast<Point^>(geometry) != nullptr)
				{
					IList<Coordinate^> ^newCoordinates = Edit(geometry->Coordinates, geometry);
					return factory->CreatePoint((newCoordinates->Count > 0) ? newCoordinates[0] : nullptr);
				}

				return geometry;
			}
		}
	}
}
