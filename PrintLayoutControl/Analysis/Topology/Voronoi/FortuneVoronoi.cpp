#include "FortuneVoronoi.h"
#include "VoronoiGraph.h"
#include "VEvent.h"
#include "VNode.h"
#include "ToolBox.h"
#include "VoronoiEdge.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace System::Linq;
namespace MapWindow
{
	namespace Analysis
	{

		double Fortune::ParabolicCut(double x1, double y1, double x2, double y2, double ys)
		{
			if (x1 == x2 && y1 == y2)
			{
				throw gcnew Exception("Identical datapoints are not allowed!");
			}

			if (y1 == ys && y2 == ys)
			{
				return (x1 + x2) / 2;
			}
			if (y1 == ys)
			{
				return x1;
			}
			if (y2 == ys)
			{
				return x2;
			}
			double a1 = 1 / (2 * (y1 - ys));
			double a2 = 1 / (2 * (y2 - ys));
			if (a1 == a2)
			{
				return (x1 + x2) / 2;
			}
			double xs1 = 0.5 / (2 * a1 - 2 * a2) * (4 * a1 * x1 - 4 * a2 * x2 + 2 * Math::Sqrt(-8 * a1 * x1 * a2 * x2 - 2 * a1 * y1 + 2 * a1 * y2 + 4 * a1 * a2 * x2 * x2 + 2 * a2 * y1 + 4 * a2 * a1 * x1 * x1 - 2 * a2 * y2));
			double xs2 = 0.5 / (2 * a1 - 2 * a2) * (4 * a1 * x1 - 4 * a2 * x2 - 2 * Math::Sqrt(-8 * a1 * x1 * a2 * x2 - 2 * a1 * y1 + 2 * a1 * y2 + 4 * a1 * a2 * x2 * x2 + 2 * a2 * y1 + 4 * a2 * a1 * x1 * x1 - 2 * a2 * y2));
			if (xs1 > xs2)
			{
				double h = xs1;
				xs1 = xs2;
				xs2 = h;
			}
			return y1 >= y2 ? xs2 : xs1;


		}

		Vector2 Fortune::CircumCircleCenter(Vector2 a, Vector2 b, Vector2 c)
		{
			if (a == b || b == c || a == c)
			{
				throw gcnew Exception("Need three different points!");
			}
			double tx = (a.X + c.X) / 2;
			double ty = (a.Y + c.Y) / 2;

			double vx = (b.X + c.X) / 2;
			double vy = (b.Y + c.Y) / 2;

			double ux, uy, wx, wy;

			if (a.X == c.X)
			{
				ux = 1;
				uy = 0;
			}
			else
			{
				ux = (c.Y - a.Y) / (a.X - c.X);
				uy = 1;
			}

			if (b.X == c.X)
			{
				wx = -1;
				wy = 0;
			}
			else
			{
				wx = (b.Y - c.Y) / (b.X - c.X);
				wy = -1;
			}

			double alpha = (wy * (vx - tx) - wx * (vy - ty)) / (ux * wy - wx * uy);

			return Vector2(tx + alpha * ux, ty + alpha * uy);
		}

		VoronoiGraph ^Fortune::ComputeVoronoiGraph(array<array<double>^> ^vertices, double tolerance, bool cleanup)
		{
			Vector2::Tolerance = tolerance;
			DoCleanup = cleanup;
			return ComputeVoronoiGraph(vertices);
		}

		VoronoiGraph ^Fortune::ComputeVoronoiGraph(array<array<double>^> ^vertices)
		{
			//BinaryPriorityQueue pq = new BinaryPriorityQueue();
			SortedDictionary<VEvent^, VEvent^> ^pq = gcnew SortedDictionary<VEvent^, VEvent^>();


			Dictionary<VDataNode^, VCircleEvent^> ^currentCircles = gcnew Dictionary<VDataNode^, VCircleEvent^>();
			VoronoiGraph ^vg = gcnew VoronoiGraph();
			VNode ^rootNode = nullptr;
			for each (array<double> ^vertex in vertices)
			{
				//pq.Push(new VDataEvent(new Vector(vertex)));
				VDataEvent ^e = gcnew VDataEvent(Vector2(vertex));
				if (pq->ContainsKey(e))
				{
					continue;
				}
				pq->Add(e, e);
			}


			while (pq->Count > 0)
			{

				//VEvent ve = pq.Pop() as VEvent;
				VEvent ^ve = pq->First().Key;
				pq->Remove(ve);


				array<VDataNode^> ^circleCheckList = gcnew array<VDataNode^> { };
				if (dynamic_cast<VDataEvent^>(ve) != nullptr)
				{
					rootNode = VNode::ProcessDataEvent(dynamic_cast<VDataEvent^>(ve), rootNode, vg, ve->Y, circleCheckList);
				}
				else if (dynamic_cast<VCircleEvent^>(ve) != nullptr)
				{
					currentCircles->Remove((safe_cast<VCircleEvent^>(ve))->NodeN);
					if (!(safe_cast<VCircleEvent^>(ve))->Valid)
					{
						continue;
					}
					rootNode = VNode::ProcessCircleEvent(dynamic_cast<VCircleEvent^>(ve), rootNode, vg, circleCheckList);
				}
				else if (ve != nullptr)
				{
					throw gcnew Exception("Got event of type " + ve->GetType() + "!");
				}
				for each (VDataNode ^vd in circleCheckList)
				{
					if (currentCircles->ContainsKey(vd))
					{
						currentCircles[vd]->Valid = false;
						currentCircles->Remove(vd);
					}
					if (ve == nullptr)
					{
						continue;
					}
					VCircleEvent ^vce = VNode::CircleCheckDataNode(vd, ve->Y);
					if (vce == nullptr)
					{
						continue;
					}
					//pq.Push(vce);
					pq->Add(vce, vce);

					currentCircles[vd] = vce;
				}
				if (!(dynamic_cast<VDataEvent^>(ve) != nullptr))
				{
					continue;
				}
				Vector2 dp = (safe_cast<VDataEvent^>(ve))->DataPoint;
				for each (VCircleEvent ^vce in currentCircles->Values)
				{
					if (MathTools::Dist(dp.X, dp.Y, vce->Center.X, vce->Center.Y) < vce->Y - vce->Center.Y && Math::Abs(MathTools::Dist(dp.X, dp.Y, vce->Center.X, vce->Center.Y) - (vce->Y - vce->Center.Y)) > 1e-10)
					{
						vce->Valid = false;
					}
				}
			}

			// This is where the MapWindow version should exit since it uses the HandleBoundaries
			// function instead.  The following code is needed for Benjamin Ditter's original process to work.
			if (!DoCleanup)
			{
				return vg;
			}

			VNode::CleanUpTree(rootNode);
			for each (VoronoiEdge ^ve in vg->Edges)
			{
				if (ve->Done)
				{
					continue;
				}
				if (ve->VVertexB != VVUnkown)
				{
					continue;
				}
				ve->AddVertex(VVInfinite);
				if (Math::Abs(ve->LeftData.Y - ve->RightData.Y) < 1e-10 && ve->LeftData.X < ve->RightData.X)
				{
					Vector2 t = ve->LeftData;
					ve->LeftData = ve->RightData;
					ve->RightData = t;
				}
			}

			ArrayList ^minuteEdges = gcnew ArrayList();
			for each (VoronoiEdge ^ve in vg->Edges)
			{
				if (ve->IsPartlyInfinite || !ve->VVertexA.Equals(ve->VVertexB))
				{
					continue;
				}
				minuteEdges->Add(ve);
				// prevent rounding errors from expanding to holes
				for each (VoronoiEdge ^ve2 in vg->Edges)
				{
					if (ve2->VVertexA.Equals(ve->VVertexA))
					{
						ve2->VVertexA = ve->VVertexA;
					}
					if (ve2->VVertexB.Equals(ve->VVertexA))
					{
						ve2->VVertexB = ve->VVertexA;
					}
				}
			}
			for each (VoronoiEdge ^ve in minuteEdges)
			{
				vg->Edges->Remove(ve);
			}

			return vg;
		}

		VoronoiGraph ^Fortune::FilterVg(VoronoiGraph ^vg, double minLeftRightDist)
		{
			VoronoiGraph ^vgErg = gcnew VoronoiGraph();
			for each (VoronoiEdge ^ve in vg->Edges)
			{
				if (ve->LeftData.Distance(ve->RightData) >= minLeftRightDist)
				{
					vgErg->Edges->Add(ve);
				}
			}
			for each (VoronoiEdge ^ve in vgErg->Edges)
			{
				vgErg->Vertices->Add(ve->VVertexA);
				vgErg->Vertices->Add(ve->VVertexB);
			}
			return vgErg;
		}
	}
}
