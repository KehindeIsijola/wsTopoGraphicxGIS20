using namespace System;

#include "SimpleGeometryPrecisionReducer.h"

using namespace System::Collections::Generic;
using namespace MapWindow::Geometries::Utilities;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Precision
			{

				SimpleGeometryPrecisionReducer::SimpleGeometryPrecisionReducer(PrecisionModel ^pm)
				{
					_newPrecisionModel = pm;
				}

				bool SimpleGeometryPrecisionReducer::RemoveCollapsedComponents::get()
				{
					return _removeCollapsed;
				}

				void SimpleGeometryPrecisionReducer::RemoveCollapsedComponents::set(bool value)
				{
					_removeCollapsed = value;
				}

				bool SimpleGeometryPrecisionReducer::ChangePrecisionModel::get()
				{
					return _changePrecisionModel;
				}

				void SimpleGeometryPrecisionReducer::ChangePrecisionModel::set(bool value)
				{
					_changePrecisionModel = value;
				}

				IGeometry ^SimpleGeometryPrecisionReducer::Reduce(IGeometry ^geom)
				{
					GeometryEditor ^geomEdit;
					if (_changePrecisionModel)
					{
						// GeometryFactory newFactory = new GeometryFactory(_newPrecisionModel, geom.SRID);
						GeometryFactory ^newFactory = gcnew GeometryFactory(_newPrecisionModel);
						geomEdit = gcnew GeometryEditor(newFactory);
					}
					else
					{
					// don't change point factory
					geomEdit = gcnew GeometryEditor();
					}
					return geomEdit->Edit(geom, gcnew PrecisionReducerCoordinateOperation(this));
				}

				SimpleGeometryPrecisionReducer::PrecisionReducerCoordinateOperation::PrecisionReducerCoordinateOperation(SimpleGeometryPrecisionReducer ^container)
				{
					_container = container;
				}

				IList<Coordinate^> ^SimpleGeometryPrecisionReducer::PrecisionReducerCoordinateOperation::Edit(IList<Coordinate^> ^coordinates, IGeometry ^geom)
				{
					if (coordinates->Count == 0)
					{
						return nullptr;
					}

					array<Coordinate^> ^reducedCoords = gcnew array<Coordinate^>(coordinates->Count);
					// copy coordinates and reduce
					for (int i = 0; i < coordinates->Count; i++)
					{
						Coordinate ^coord = gcnew Coordinate(coordinates[i]);
						(gcnew PrecisionModel(_container->_newPrecisionModel))->MakePrecise(coord);
						reducedCoords[i] = coord;
					}

					// remove repeated points, to simplify returned point as much as possible
					CoordinateList ^noRepeatedCoordList = gcnew CoordinateList(reducedCoords, false);
					array<Coordinate^> ^noRepeatedCoords = noRepeatedCoordList->ToCoordinateArray();

					/*
					* Check to see if the removal of repeated points
					* collapsed the coordinate List to an invalid length
					* for the type of the parent point.
					* It is not necessary to check for Point collapses, since the coordinate list can
					* never collapse to less than one point.
					* If the length is invalid, return the full-length coordinate array
					* first computed, or null if collapses are being removed.
					* (This may create an invalid point - the client must handle this.)
					*/
					int minLength = 0;
					if (dynamic_cast<LineString^>(geom) != nullptr)
					{
						minLength = 2;
					}
					if (dynamic_cast<LinearRing^>(geom) != nullptr)
					{
						minLength = 4;
					}

					array<Coordinate^> ^collapsedCoords = reducedCoords;
					if (_container->_removeCollapsed)
					{
						collapsedCoords = nullptr;
					}

					// return null or orginal length coordinate array
					if (noRepeatedCoords->Length < minLength)
					{
						return collapsedCoords;
					}

					// ok to return shorter coordinate array
					return noRepeatedCoords;
				}
			}
		}
	}
}
