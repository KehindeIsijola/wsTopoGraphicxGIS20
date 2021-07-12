#include "Voronoi.h"
#include "FortuneVoronoi.h"
#include "VoronoiGraph.h"
#include "VoronoiEdge.h"
#include "Vector2.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace MapWindow::Data;
using namespace MapWindow::Geometries;
using namespace MapWindow::Main;
namespace MapWindow
{
	namespace Analysis
	{

		IFeatureSet ^Voronoi::DelaunayLines(IFeatureSet ^points)
		{
			array<array<double>^> ^vertices = points->Vertices;
			VoronoiGraph ^gp = Fortune::ComputeVoronoiGraph(vertices);

			FeatureSet ^result = gcnew FeatureSet();
			for each (VoronoiEdge ^edge in gp->Edges)
			{
				Coordinate ^c1 = edge->RightData.ToCoordinate();
				Coordinate ^c2 = edge->LeftData.ToCoordinate();
				LineString ^ls = gcnew LineString(gcnew List<Coordinate^>(gcnew array<Coordinate^> {c1, c2}));
				Feature ^f = gcnew Feature(ls);
				result->AddFeature(f);
			}
			return result;

		}

		IFeatureSet ^Voronoi::VoronoiLines(IFeatureSet ^points)
		{
			array<array<double>^> ^vertices = points->Vertices;
			VoronoiGraph ^gp = Fortune::ComputeVoronoiGraph(vertices);

			HandleBoundaries(gp, points->Envelope);

			FeatureSet ^result = gcnew FeatureSet();
			for each (VoronoiEdge ^edge in gp->Edges)
			{
				Coordinate ^c1 = edge->VVertexA.ToCoordinate();
				Coordinate ^c2 = edge->VVertexB.ToCoordinate();
				LineString ^ls = gcnew LineString(gcnew List<Coordinate^>(gcnew array<Coordinate^> {c1, c2}));
				Feature ^f = gcnew Feature(ls);
				result->AddFeature(f);
			}
			return result;

		}

		IFeatureSet ^Voronoi::VoronoiPolygons(IFeatureSet ^points, bool cropToExtent, IProgressHandler ^progHandler)
		{
			IFeatureSet ^fs = gcnew FeatureSet();
			VoronoiPolygons(points, fs, cropToExtent, progHandler);
			return fs;
		}

		void Voronoi::VoronoiPolygons(IFeatureSet ^points, IFeatureSet ^result, bool cropToExtent, IProgressHandler ^progHandler)
		{
			array<array<double>^> ^vertices = points->Vertices;
			VoronoiGraph ^gp = Fortune::ComputeVoronoiGraph(vertices);

			IEnvelope ^env = points->Envelope;
			env->ExpandBy(env->Width / 100, env->Height / 100);
			IPolygon ^bounds = env->ToPolygon();

			// Convert undefined coordinates to a defined coordinate.
			HandleBoundaries(gp, env);



			for (int i = 0; i < vertices->Length; i++)
			{
				array<double> ^point = vertices[i];
				List<VoronoiEdge^> ^myEdges = gcnew List<VoronoiEdge^>();
				Vector2 v = Vector2(point);
				for each (VoronoiEdge ^edge in gp->Edges)
				{
					if (!v.Equals(edge->RightData) && !v.Equals(edge->LeftData))
					{
						continue;
					}
					myEdges->Add(edge);
				}



				List<Coordinate^> ^coords = gcnew List<Coordinate^>();

				VoronoiEdge ^firstEdge = myEdges[0];

				coords->Add(firstEdge->VVertexA.ToCoordinate());
				coords->Add(firstEdge->VVertexB.ToCoordinate());
				Vector2 previous = firstEdge->VVertexB;
				myEdges->Remove(myEdges[0]);
				Vector2 start = firstEdge->VVertexA;
				while (myEdges->Count > 0)
				{
					for (int j = 0; j < myEdges->Count; j++)
					{
						VoronoiEdge ^edge = myEdges[j];
						if (edge->VVertexA.Equals(previous))
						{
							previous = edge->VVertexB;
							Coordinate ^c = previous.ToCoordinate();
							coords->Add(c);
							myEdges->Remove(edge);
							break;
						}
						// couldn't match by adding to the end, so try adding to the beginning
						if (edge->VVertexB.Equals(start))
						{
							start = edge->VVertexA;
							coords->Insert(0, start.ToCoordinate());
							myEdges->Remove(edge);
							break;
						}

						// I don't like the reverse situation, but it seems necessary.
						if (edge->VVertexB.Equals(previous))
						{
							previous = edge->VVertexA;
							Coordinate ^c = previous.ToCoordinate();
							coords->Add(c);
							myEdges->Remove(edge);
							break;
						}
						if (edge->VVertexA.Equals(start))
						{
							start = edge->VVertexB;
							coords->Insert(0, start.ToCoordinate());
							myEdges->Remove(edge);
							break;
						}

					}
				}
				for (int j = 0; j < coords->Count; j++)
				{
					Coordinate ^cA = coords[j];
					// Remove NAN values
					if (double::IsNaN(cA->X) || double::IsNaN(cA->Y))
					{
						coords->Remove(cA);
					}
					// Remove duplicate coordinates
					for (int k = j + 1; k < coords->Count; k++)
					{
						Coordinate ^cB = coords[k];
						if (cA->Equals2D(cB))
						{
							coords->Remove(cB);
						}
					}
				}
				for each (Coordinate ^coord in coords)
				{
					if (double::IsNaN(coord->X) || double::IsNaN(coord->Y))
					{
						coords->Remove(coord);
					}
				}
				if (coords->Count <= 2)
				{
					continue;
				}

				Polygon ^pg = gcnew Polygon(coords);

				if (cropToExtent)
				{
					try
					{
						IGeometry ^g = pg->Intersection(bounds);
						IPolygon ^p = dynamic_cast<IPolygon^>(g);
						if (p != nullptr)
						{
							Feature ^f = gcnew Feature(p, result);
							f->CopyAttributes(points->Features[i]);
						}
					}
					catch (Exception ^e1)
					{
						Feature ^f = gcnew Feature(pg, result);
						f->CopyAttributes(points->Features[i]);
					}


				}
				else
				{
					Feature ^f = gcnew Feature(pg, result);
					f->CopyAttributes(points->Features[i]);
				}
			}

			return;






		}

		void Voronoi::HandleBoundaries(VoronoiGraph ^graph, IEnvelope ^bounds)
		{

			List<ILineString^> ^boundSegments = gcnew List<ILineString^>();
			List<VoronoiEdge^> ^unboundEdges = gcnew List<VoronoiEdge^>();
			// Identify bound edges for intersection testing
			for each (VoronoiEdge ^edge in graph->Edges)
			{
				if (edge->VVertexA.ContainsNan() || edge->VVertexB.ContainsNan())
				{
					unboundEdges->Add(edge);
					continue;
				}
				boundSegments->Add(gcnew LineString(gcnew List<Coordinate^>(gcnew array<Coordinate^> {edge->VVertexA.ToCoordinate(), edge->VVertexB.ToCoordinate()})));
			}

			// calculate a length to extend a ray to look for intersections
			IEnvelope ^env = bounds;
			double h = env->Height;
			double w = env->Width;
			double len = Math::Sqrt(w * w + h * h); // len is now long enough to pass entirely through the dataset no matter where it starts

			for each (VoronoiEdge ^edge in unboundEdges)
			{
				// the unbound line passes thorugh start
				Coordinate ^start = (edge->VVertexB.ContainsNan()) ? edge->VVertexA.ToCoordinate() : edge->VVertexB.ToCoordinate();

				// the unbound line should have a direction normal to the line joining the left and right source points
				double dx = edge->LeftData.X - edge->RightData.X;
				double dy = edge->LeftData.Y - edge->RightData.Y;
				double l = Math::Sqrt(dx * dx + dy * dy);



				// the slope of the bisector between left and right
				double sx = -dy / l;
				double sy = dx / l;

				Coordinate ^center = bounds->Center();
				if ((start->X > center->X && start->Y > center->Y) || (start->X < center->X && start->Y < center->Y))
				{
					sx = dy / l;
					sy = -dx / l;
				}

				Coordinate ^end1 = gcnew Coordinate(start->X + len * sx, start->Y + len * sy);
				Coordinate ^end2 = gcnew Coordinate(start->X - sx * len, start->Y - sy * len);

				Coordinate ^end = (end1->Distance(center) < end2->Distance(center)) ? end2 : end1;
				if (bounds->Contains(end))
				{
					end = gcnew Coordinate(start->X - sx * len, start->Y - sy * len);
				}
				if (edge->VVertexA.ContainsNan())
				{
					edge->VVertexA = Vector2(end->ToArray());
				}
				else
				{
					edge->VVertexB = Vector2(end->ToArray());
				}




			}

		}
	}
}
