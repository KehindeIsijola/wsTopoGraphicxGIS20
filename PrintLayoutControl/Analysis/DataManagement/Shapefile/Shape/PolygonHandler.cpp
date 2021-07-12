#include "PolygonHandler.h"
#include "../../BigEndianBinaryReader.h"
#include "../ShapefileException.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace MapWindow::Analysis::Topology::Algorithm;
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

					ShapeGeometryTypes ^PolygonHandler::ShapeType::get()
					{
						return ShapeGeometryTypes::Polygon;
					}

					IGeometry ^PolygonHandler::Read(BigEndianBinaryReader ^file, IGeometryFactory ^geometryFactory)
					{
						int shapeTypeNum = file->ReadInt32();
						ShapeGeometryTypes ^shapeType = safe_cast<ShapeGeometryTypes^>(Enum::Parse(ShapeGeometryTypes::typeid, shapeTypeNum.ToString()));
						if (!(shapeType == ShapeGeometryTypes::Polygon || shapeType == ShapeGeometryTypes::PolygonM || shapeType == ShapeGeometryTypes::PolygonZ || shapeType == ShapeGeometryTypes::PolygonZM))
						{
							throw gcnew ShapefileException("Attempting to load a non-polygon as polygon.");
						}

						// Read and for now ignore bounds.
						array<double> ^box = gcnew array<double>(4);
						for (int i = 0; i < 4; i++)
						{
							box[i] = file->ReadDouble();
						}

						int numParts = file->ReadInt32();
						int numPoints = file->ReadInt32();
						array<int> ^partOffsets = gcnew array<int>(numParts);
						for (int i = 0; i < numParts; i++)
						{
							partOffsets[i] = file->ReadInt32();
						}

						ArrayList ^shells = gcnew ArrayList();
						ArrayList ^holes = gcnew ArrayList();

						for (int part = 0; part < numParts; part++)
						{
							int start = partOffsets[part];
							int finish;
							if (part == numParts - 1)
							{
								 finish = numPoints;
							}
							else
							{
								finish = partOffsets[part + 1];
							}
							int length = finish - start;
							CoordinateList ^points = gcnew CoordinateList();
							for (int i = 0; i < length; i++)
							{
								Coordinate ^external = gcnew Coordinate(file->ReadDouble(), file->ReadDouble());
								(gcnew PrecisionModel(geometryFactory->PrecisionModel))->MakePrecise(external);
								Coordinate ^internalCoord = external;
								points->Add(internalCoord);
							}

							ILinearRing ^ring = geometryFactory->CreateLinearRing(points->ToArray());

							// If shape have only a part, jump orientation check and add to shells
							if (numParts == 1)
							{
								shells->Add(ring);
							}
							else
							{
								// Orientation check
								if (CGAlgorithms::IsCounterClockwise(points->ToArray()))
								{
									holes->Add(ring);
								}
								else
								{
									shells->Add(ring);
								}
							}
						}

						// Now we have a list of all shells and all holes
						ArrayList ^holesForShells = gcnew ArrayList(shells->Count);
						for (int i = 0; i < shells->Count; i++)
						{
							holesForShells->Add(gcnew ArrayList());
						}
						// Find holes
						for (int i = 0; i < holes->Count; i++)
						{
							LinearRing ^testRing = safe_cast<LinearRing^>(holes[i]);
							LinearRing ^minShell = nullptr;
							IEnvelope ^minEnv = nullptr;
							IEnvelope ^testEnv = testRing->EnvelopeInternal;
							Coordinate ^testPt = testRing->GetCoordinateN(0);
							LinearRing ^tryRing;
							for (int j = 0; j < shells->Count; j++)
							{
								tryRing = safe_cast<LinearRing^>(shells[j]);
								IEnvelope ^tryEnv = tryRing->EnvelopeInternal;
								if (minShell != nullptr)
								{
									minEnv = minShell->EnvelopeInternal;
								}
								bool isContained = false;
								CoordinateList ^coordList = gcnew CoordinateList(tryRing->Coordinates);
								if (tryEnv->Contains(testEnv) && (CGAlgorithms::IsPointInRing(testPt, coordList->ToArray()) || (PointInList(testPt, coordList))))
								{
									isContained = true;
								}

								// Check if this new containing ring is smaller than the current minimum ring
								if (isContained)
								{
									if (minShell == nullptr || minEnv->Contains(tryEnv))
									{
										minShell = tryRing;
									}

									// Suggested by Brian Macomber and added 3/28/2006:
									// holes were being found but never added to the holesForShells array
									// so when converted to geometry by the factory, the inner rings were never created.
									ArrayList ^holesForThisShell = safe_cast<ArrayList^>(holesForShells[j]);
									holesForThisShell->Add(holes[i]);
								}
							}
						}

						array<IPolygon^> ^polygons = gcnew array<Polygon^>(shells->Count);
						for (int i = 0; i < shells->Count; i++)
						{
							polygons[i] = geometryFactory->CreatePolygon(safe_cast<LinearRing^>(shells[i]), safe_cast<array<LinearRing^>^>((safe_cast<ArrayList^>(holesForShells[i]))->ToArray(LinearRing::typeid)));
						}

						if (polygons->Length == 1)
						{
							return polygons[0];
						}
						// It's a multi part
						return geometryFactory->CreateMultiPolygon(polygons);
					}

					void PolygonHandler::Write(IBasicGeometry ^geometry, System::IO::BinaryWriter ^file, IGeometryFactory ^geometryFactory)
					{
						// Diego Guidi say's: his check seems to be not useful and slow the operations...
						//  if (!geometry.IsValid)    
						//	Trace.WriteLine("Invalid polygon being written.");

						IGeometryCollection ^multi;
						if (dynamic_cast<IGeometryCollection^>(geometry) != nullptr || dynamic_cast<IMultiLineString^>(geometry) != nullptr || dynamic_cast<IMultiPoint^>(geometry) != nullptr || dynamic_cast<IMultiPolygon^>(geometry) != nullptr)
						{
							multi = safe_cast<IGeometryCollection^>(geometry);
						}
						else
						{
							IGeometryFactory ^gf;
							if (dynamic_cast<IGeometry^>(geometry) != nullptr)
							{
								gf = gcnew GeometryFactory(gcnew PrecisionModel((safe_cast<IGeometry^>(geometry))->PrecisionModel));
							}
							else
							{
								gf = gcnew GeometryFactory();
							}

							multi = gf->CreateMultiPolygon(gcnew array<Polygon^>{safe_cast<Polygon^>(geometry)});
						}

						file->Write(int::Parse(Enum::Format(ShapeGeometryTypes::typeid, ShapeType, "d")));

						IEnvelope ^box = multi->EnvelopeInternal;
						IEnvelope ^bounds = GetEnvelopeExternal(gcnew PrecisionModel(geometryFactory->PrecisionModel), box);
						file->Write(bounds->Minimum.X);
						file->Write(bounds->Minimum.Y);
						file->Write(bounds->Maximum.X);
						file->Write(bounds->Maximum.Y);

						int numParts = GetNumParts(multi);
						int numPoints = multi->NumPoints;
						file->Write(numParts);
						file->Write(numPoints);

						// write the offsets to the points
						int offset = 0;
						for (int part = 0; part < multi->NumGeometries; part++)
						{
							// offset to the shell points
							Polygon ^polygon = safe_cast<Polygon^>(multi->Geometries[part]);
							file->Write(offset);
							offset = offset + polygon->ExteriorRing.NumPoints;

							// offstes to the holes
							for each (LinearRing ^ring in polygon->Holes)
							{
								file->Write(offset);
								offset = offset + ring->NumPoints;
							}
						}

						// write the points 
						for (int part = 0; part < multi->NumGeometries; part++)
						{
							Polygon ^poly = safe_cast<Polygon^>(multi->Geometries[part]);
							WriteCoords(poly->Shell.Coordinates, file);
							for each (ILinearRing ^ring in poly->Holes)
							{
								WriteCoords(ring->Coordinates, file);
							}
						}
					}

					void PolygonHandler::WriteCoords(IEnumerable<Coordinate^> ^points, System::IO::BinaryWriter ^file)
					{
						Coordinate ^external;
						for each (Coordinate ^point in points)
						{
							// external = geometryFactory.PrecisionModel.ToExternal(point);
							external = point;
							file->Write(external->X);
							file->Write(external->Y);
						}
					}

					int PolygonHandler::GetLength(IBasicGeometry ^geometry)
					{
						int numParts = geometry->NumGeometries;
						return (22 + (2 * numParts) + geometry->NumPoints * 8);
					}

					int PolygonHandler::GetNumParts(IGeometry ^geometry)
					{
						int numParts = 0;
						if (dynamic_cast<MultiPolygon^>(geometry) != nullptr)
						{
							MultiPolygon ^mpoly = dynamic_cast<MultiPolygon^>(geometry);
							for each (Polygon ^poly in mpoly->Geometries)
							{
								numParts = numParts + poly->Holes->Length + 1;
							}
						}
						else if (dynamic_cast<Polygon^>(geometry) != nullptr)
						{
							numParts = (safe_cast<Polygon^>(geometry))->Holes->Length + 1;
						}
						else
						{
							throw gcnew InvalidOperationException("Should not get here.");
						}
						return numParts;
					}

					bool PolygonHandler::PointInList(Coordinate ^testPoint, IEnumerable<Coordinate^> ^pointList)
					{
						for each (Coordinate ^p in pointList)
						{
							if (p->Equals2D(testPoint))
							{
								return true;
							}
						}
						return false;
					}
				}
			}
		}
	}
}
