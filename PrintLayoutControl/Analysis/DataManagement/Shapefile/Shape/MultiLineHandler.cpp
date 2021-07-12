#include "MultiLineHandler.h"
#include "../../BigEndianBinaryReader.h"
#include "../ShapefileException.h"

using namespace System;
using namespace MapWindow::Geometries;
using namespace System::Linq;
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

					MultiLineHandler::MultiLineHandler() : ShapeHandler()
					{
					}

					ShapeGeometryTypes ^MultiLineHandler::ShapeType::get()
					{
						return ShapeGeometryTypes::LineString;
					}

					IGeometry ^MultiLineHandler::Read(BigEndianBinaryReader ^file, IGeometryFactory ^geometryFactory)
					{
						int shapeTypeNum = file->ReadInt32();
						ShapeGeometryTypes ^shapeType = safe_cast<ShapeGeometryTypes^>(Enum::Parse(ShapeGeometryTypes::typeid, shapeTypeNum.ToString()));
						if (!(shapeType == ShapeGeometryTypes::LineString || shapeType == ShapeGeometryTypes::LineStringM || shapeType == ShapeGeometryTypes::LineStringZ || shapeType == ShapeGeometryTypes::LineStringZM))
						{
							throw gcnew ShapefileException("Attempting to load a non-arc as arc.");
						}

						//read and for now ignore bounds.
						array<double> ^box = gcnew array<double>(4);
						for (int i = 0; i < 4; i++)
						{
							double d = file->ReadDouble();
							box[i] = d;
						}

						int numParts = file->ReadInt32();
						int numPoints = file->ReadInt32();
						array<int> ^partOffsets = gcnew array<int>(numParts);
						for (int i = 0; i < numParts; i++)
						{
							partOffsets[i] = file->ReadInt32();
						}

						array<ILineString^> ^lines = gcnew array<LineString^>(numParts);
						int start, finish, length;
						for (int part = 0; part < numParts; part++)
						{
							start = partOffsets[part];
							if (part == numParts - 1)
							{
								 finish = numPoints;
							}
							else
							{
								finish = partOffsets[part + 1];
							}
							length = finish - start;
							CoordinateList ^points = gcnew CoordinateList();
							Coordinate ^external;
							for (int i = 0; i < length; i++)
							{
								external = gcnew Coordinate(file->ReadDouble(),file->ReadDouble());
								// points.Add(geometryFactory.PrecisionModel.ToInternal(external));
								(gcnew PrecisionModel(geometryFactory->PrecisionModel))->MakePrecise(external);
								points->Add(external);
							}
							lines[part] = geometryFactory->CreateLineString(points->ToArray());
						}
						return geometryFactory->CreateMultiLineString(lines);
					}

					void MultiLineHandler::Write(IBasicGeometry ^geometry, System::IO::BinaryWriter ^file, IGeometryFactory ^geometryFactory)
					{
						MultiLineString ^multi = safe_cast<MultiLineString^>(geometry);
						file->Write(int::Parse(Enum::Format(ShapeGeometryTypes::typeid, this->ShapeType, "d")));

						IEnvelope ^box = multi->EnvelopeInternal;
						file->Write(box->Minimum.X);
						file->Write(box->Minimum.Y);
						file->Write(box->Maximum.X);
						file->Write(box->Maximum.Y);

						int numParts = multi->NumGeometries;
						int numPoints = multi->NumPoints;

						file->Write(numParts);
						file->Write(numPoints);

						// write the offsets
						int offset = 0;
						for (int i = 0; i < numParts; i++)
						{
							IGeometry ^g = multi->GetGeometryN(i);
							file->Write(offset);
							offset = offset + g->NumPoints;
						}

						Coordinate ^external;
						for (int part = 0; part < numParts; part++)
						{
							CoordinateList ^points = gcnew CoordinateList(multi->GetGeometryN(part).Coordinates);
							for (int i = 0; i < points->Count; i++)
							{
								// external = geometryFactory.PrecisionModel.ToExternal((Coordinate)points[i]);
								external = safe_cast<Coordinate^>(points[i]);
								file->Write(external->X);
								file->Write(external->Y);
							}
						}
					}

					int MultiLineHandler::GetLength(IBasicGeometry ^geometry)
					{
						int numParts = geometry->NumGeometries;
						return (22 + (2 * numParts) + geometry->NumPoints * 8);
					}

					int MultiLineHandler::GetNumParts(IGeometry ^geometry)
					{
						int numParts = 1;
						if (dynamic_cast<MultiLineString^>(geometry) != nullptr)
						{
							numParts = (safe_cast<MultiLineString^>(geometry))->Geometries->Length;
						}
						return numParts;
					}
				}
			}
		}
	}
}
