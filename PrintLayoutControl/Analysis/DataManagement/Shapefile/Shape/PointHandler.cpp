#include "PointHandler.h"
#include "../../BigEndianBinaryReader.h"
#include "../ShapefileException.h"

using namespace System;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace DataManagement
		{
			namespace Shapefile
			{
				namespace Shape
				{

					PointHandler::PointHandler() : ShapeHandler()
					{
					}

					ShapeGeometryTypes ^PointHandler::ShapeType::get()
					{
						return ShapeGeometryTypes::Point;
					}

					IGeometry ^PointHandler::Read(BigEndianBinaryReader ^file, IGeometryFactory ^geometryFactory)
					{
						int shapeTypeNum = file->ReadInt32();
						ShapeGeometryTypes ^shapeType = safe_cast<ShapeGeometryTypes^>(Enum::Parse(ShapeGeometryTypes::typeid, shapeTypeNum.ToString()));
						if ((shapeType == ShapeGeometryTypes::LineString || shapeType == ShapeGeometryTypes::LineStringM || shapeType == ShapeGeometryTypes::LineStringZ || shapeType == ShapeGeometryTypes::LineStringZM || shapeType == ShapeGeometryTypes::MultiPatch || shapeType == ShapeGeometryTypes::NullShape || shapeType == ShapeGeometryTypes::Polygon || shapeType == ShapeGeometryTypes::PolygonM || shapeType == ShapeGeometryTypes::PolygonZ || shapeType == ShapeGeometryTypes::PolygonZM))
						{
							throw gcnew ShapefileException("Attempting to load a non-point shapefile as point.");
						}
						double x = file->ReadDouble();
						double y = file->ReadDouble();
						Coordinate ^external = gcnew Coordinate(x,y);
						// return geometryFactory.CreatePoint(geometryFactory.PrecisionModel.ToInternal(external));
						(gcnew PrecisionModel(geometryFactory->PrecisionModel))->MakePrecise(external);
						return geometryFactory->CreatePoint(external);
					}

					void PointHandler::Write(IBasicGeometry ^geometry, System::IO::BinaryWriter ^file, IGeometryFactory ^geometryFactory)
					{
						file->Write(int::Parse(Enum::Format(ShapeGeometryTypes::typeid, this->ShapeType, "d")));
						// Coordinate external = geometryFactory.PrecisionModel.ToExternal( geometry.Coordinates[0] );
						Coordinate ^external = geometry->Coordinates[0];
						file->Write(external->X);
						file->Write(external->Y);
					}

					int PointHandler::GetLength(IBasicGeometry ^geometry)
					{
						return 10; // The length of two doubles in 16bit words + the shapeType
					}
				}
			}
		}
	}
}
