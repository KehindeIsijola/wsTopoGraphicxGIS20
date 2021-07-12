#include "MultiPointHandler.h"
#include "../../BigEndianBinaryReader.h"
#include "../ShapefileException.h"

using namespace System;
using namespace System::Collections;
using namespace System::Diagnostics;
using namespace MapWindow::Analysis::Topology::Algorithm;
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

					MultiPointHandler::MultiPointHandler()
					{
					}

					ShapeGeometryTypes ^MultiPointHandler::ShapeType::get()
					{
						return ShapeGeometryTypes::MultiPoint;
					}

					IGeometry ^MultiPointHandler::Read(BigEndianBinaryReader ^file, IGeometryFactory ^geometryFactory)
					{
						int shapeTypeNum = file->ReadInt32();
						ShapeGeometryTypes ^shapeType = safe_cast<ShapeGeometryTypes^>(Enum::Parse(ShapeGeometryTypes::typeid, shapeTypeNum.ToString()));
						if (!(shapeType == ShapeGeometryTypes::MultiPoint || shapeType == ShapeGeometryTypes::MultiPointM || shapeType == ShapeGeometryTypes::MultiPointZ || shapeType == ShapeGeometryTypes::MultiPointZM))
						{
							throw gcnew ShapefileException("Attempting to load a non-multipoint as multipoint.");
						}

						// Read and for now ignore bounds.
						array<double> ^box = gcnew array<double>(4);
						for (int i = 0; i < 4; i++)
						{
							box[i] = file->ReadDouble();
						}

						// Read points
						int numPoints = file->ReadInt32();
						array<Coordinate^> ^points = gcnew array<Coordinate^>(numPoints);
						for (int i = 0; i < numPoints; i++)
						{
							points[i] = gcnew Coordinate(file->ReadDouble(), file->ReadDouble());
						}
						return geometryFactory->CreateMultiPoint(points);
					}

					void MultiPointHandler::Write(IBasicGeometry ^geometry, System::IO::BinaryWriter ^file, IGeometryFactory ^geometryFactory)
					{
						if (!(dynamic_cast<MultiPoint^>(geometry) != nullptr))
						{
							throw gcnew ArgumentException("Geometry Type error: MultiPoint expected, but the type retrieved is " + geometry->GetType()->Name);
						}

						//if (!geometry.IsValid)
						//	Trace.WriteLine("Invalid multipoint being written.");

						MultiPoint ^mpoint = dynamic_cast<MultiPoint^>(geometry);

						file->Write(int::Parse(Enum::Format(ShapeGeometryTypes::typeid, this->ShapeType, "d")));

						IEnvelope ^box = geometry->Envelope;
						IEnvelope ^bounds = ShapeHandler::GetEnvelopeExternal(gcnew PrecisionModel(geometryFactory->PrecisionModel), box);
						file->Write(bounds->Minimum.X);
						file->Write(bounds->Minimum.Y);
						file->Write(bounds->Maximum.X);
						file->Write(bounds->Maximum.Y);

						int numPoints = mpoint->NumPoints;
						file->Write(numPoints);

						// write the points 
						for (int i = 0; i < numPoints; i++)
						{
							Point ^point = safe_cast<Point^>(mpoint->Geometries[i]);
							file->Write(point->X);
							file->Write(point->Y);
						}
					}

					int MultiPointHandler::GetLength(IBasicGeometry ^geometry)
					{
						return (22 + geometry->NumPoints * 8);
					}
				}
			}
		}
	}
}
