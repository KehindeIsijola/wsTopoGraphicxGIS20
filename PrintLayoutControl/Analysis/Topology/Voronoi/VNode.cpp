#include "VNode.h"
#include "VEvent.h"
#include "VoronoiGraph.h"
#include "VoronoiEdge.h"
#include "FortuneVoronoi.h"
#include "ToolBox.h"

using namespace System;
namespace MapWindow
{
	namespace Analysis
	{

		VNode ^VNode::Left::get()
		{
			return _left;
		}

		void VNode::Left::set(VNode ^value)
		{
			_left = value;
			value->Parent = this;
		}

		VNode ^VNode::Right::get()
		{
			return _right;
		}

		void VNode::Right::set(VNode ^value)
		{
			_right = value;
			value->Parent = this;
		}

		VNode ^VNode::Parent::get()
		{
			return _parent;
		}

		void VNode::Parent::set(VNode ^value)
		{
			_parent = value;
		}

		void VNode::Replace(VNode ^childOld, VNode ^childNew)
		{
			if (Left == childOld)
			{
				Left = childNew;
			}
			else if (Right == childOld)
			{
				Right = childNew;
			}
			else
			{
				throw gcnew Exception("Child not found!");
			}
			childOld->Parent = nullptr;
		}

		VDataNode ^VNode::LeftDataNode(VNode ^current)
		{
			VNode ^c = current;
			//1. Up
			do
			{
				if (c->Parent == nullptr)
				{
					return nullptr;
				}
				if (c->Parent->Left == c)
				{
					c = c->Parent;
					continue;
				}
				c = c->Parent;
				break;
			} while (true);
			//2. One Left
			c = c->Left;
			//3. Down
			while (c->Right != nullptr)
			{
				c = c->Right;
			}
			return safe_cast<VDataNode^>(c); // Cast statt 'as' damit eine Exception kommt
		}

		VDataNode ^VNode::RightDataNode(VNode ^current)
		{
			VNode ^c = current;
			//1. Up
			do
			{
				if (c->Parent == nullptr)
				{
					return nullptr;
				}
				if (c->Parent->Right == c)
				{
					c = c->Parent;
					continue;
				}
				c = c->Parent;
				break;
			} while (true);
			//2. One Right
			c = c->Right;
			//3. Down
			while (c->Left != nullptr)
			{
				c = c->Left;
			}
			return safe_cast<VDataNode^>(c); // Cast statt 'as' damit eine Exception kommt
		}

		VEdgeNode ^VNode::EdgeToRightDataNode(VNode ^current)
		{
			VNode ^c = current;
			//1. Up
			do
			{
				if (c->Parent == nullptr)
				{
					throw gcnew Exception("No Left Leaf found!");
				}
				if (c->Parent->Right == c)
				{
					c = c->Parent;
					continue;
				}
				c = c->Parent;
				break;
			} while (true);
			return safe_cast<VEdgeNode^>(c);
		}

		VDataNode ^VNode::FindDataNode(VNode ^root, double ys, double x)
		{
			VNode ^c = root;
			do
			{
				if (dynamic_cast<VDataNode^>(c) != nullptr)
				{
					return safe_cast<VDataNode^>(c);
				}
				if ((safe_cast<VEdgeNode^>(c))->Cut(ys, x) < 0)
				{
					c = c->Left;
				}
				else
				{
					c = c->Right;
				}
			} while (true);
		}

		VNode ^VNode::ProcessDataEvent(VDataEvent ^e, VNode ^root, VoronoiGraph ^vg, double ys, array<VDataNode^> ^%circleCheckList)
		{
			if (root == nullptr)
			{
				root = gcnew VDataNode(e->DataPoint);
				circleCheckList = gcnew array<VDataNode^> {safe_cast<VDataNode^>(root)};
				return root;
			}
			//1. Find the node to be replaced
			VNode ^c = FindDataNode(root, ys, e->DataPoint.X);
			//2. Create the subtree (ONE Edge, but two VEdgeNodes)
			VoronoiEdge ^ve = gcnew VoronoiEdge();
			ve->LeftData = (safe_cast<VDataNode^>(c))->DataPoint;
			ve->RightData = e->DataPoint;
			ve->VVertexA = Fortune::VVUnkown;
			ve->VVertexB = Fortune::VVUnkown;
			vg->Edges->Add(ve);

			VNode ^subRoot;
			if (Math::Abs(ve->LeftData.Y - ve->RightData.Y) < 1e-10)
			{
				if (ve->LeftData.X < ve->RightData.X)
				{
					subRoot = gcnew VEdgeNode(ve, false);
					subRoot->Left = gcnew VDataNode(ve->LeftData);
					subRoot->Right = gcnew VDataNode(ve->RightData);
				}
				else
				{
					subRoot = gcnew VEdgeNode(ve, true);
					subRoot->Left = gcnew VDataNode(ve->RightData);
					subRoot->Right = gcnew VDataNode(ve->LeftData);
				}
				circleCheckList = gcnew array<VDataNode^> {safe_cast<VDataNode^>(subRoot->Left), safe_cast<VDataNode^>(subRoot->Right)};
			}
			else
			{
				subRoot = gcnew VEdgeNode(ve, false);
				subRoot->Left = gcnew VDataNode(ve->LeftData);
				subRoot->Right = gcnew VEdgeNode(ve, true);
				subRoot->Right->Left = gcnew VDataNode(ve->RightData);
				subRoot->Right->Right = gcnew VDataNode(ve->LeftData);
				circleCheckList = gcnew array<VDataNode^> {safe_cast<VDataNode^>(subRoot->Left), safe_cast<VDataNode^>(subRoot->Right->Left), safe_cast<VDataNode^>(subRoot->Right->Right)};
			}

			//3. Apply subtree
			if (c->Parent == nullptr)
			{
				return subRoot;
			}
			c->Parent->Replace(c, subRoot);
			return root;
		}

		VNode ^VNode::ProcessCircleEvent(VCircleEvent ^e, VNode ^root, VoronoiGraph ^vg, [System::Runtime::InteropServices::Out] array<VDataNode^> ^%circleCheckList)
		{
			VEdgeNode ^eo;
			VDataNode ^b = e->NodeN;
			VDataNode ^a = LeftDataNode(b);
			VDataNode ^c = RightDataNode(b);
			if (a == nullptr || b->Parent == nullptr || c == nullptr || !a->DataPoint.Equals(e->NodeL->DataPoint) || !c->DataPoint.Equals(e->NodeR->DataPoint))
			{
				circleCheckList = gcnew array<VDataNode^> { };
				return root; // Abbruch da sich der Graph ver�ndert hat
			}
			VEdgeNode ^eu = safe_cast<VEdgeNode^>(b->Parent);
			circleCheckList = gcnew array<MapWindow::Analysis::VDataNode^> {a, c};
			//1. Create the new Vertex
			Vector2 vNew = Vector2(e->Center.X, e->Center.Y);
			//			VNew[0] = Fortune.ParabolicCut(a.DataPoint[0],a.DataPoint[1],c.DataPoint[0],c.DataPoint[1],ys);
			//			VNew[1] = (ys + a.DataPoint[1])/2 - 1/(2*(ys-a.DataPoint[1]))*(VNew[0]-a.DataPoint[0])*(VNew[0]-a.DataPoint[0]);
			vg->Vertices->Add(vNew);
			//2. Find out if a or c are in a distand part of the tree (the other is then b's sibling) and assign the new vertex
			if (eu->Left == b) // c is sibling
			{
				eo = EdgeToRightDataNode(a);

				// replace eu by eu's Right
				eu->Parent->Replace(eu, eu->Right);
			}
			else // a is sibling
			{
				eo = EdgeToRightDataNode(b);

				// replace eu by eu's Left
				eu->Parent->Replace(eu, eu->Left);
			}
			eu->Edge->AddVertex(vNew);
			//			///////////////////// uncertain
			//			if(eo==eu)
			//				return root;
			//			/////////////////////
			eo->Edge->AddVertex(vNew);
			//2. Replace eo by new Edge
			VoronoiEdge ^ve = gcnew VoronoiEdge();
			ve->LeftData = a->DataPoint;
			ve->RightData = c->DataPoint;
			ve->AddVertex(vNew);
			vg->Edges->Add(ve);

			VEdgeNode ^ven = gcnew VEdgeNode(ve, false);
			ven->Left = eo->Left;
			ven->Right = eo->Right;
			if (eo->Parent == nullptr)
			{
				return ven;
			}
			eo->Parent->Replace(eo, ven);
			return root;
		}

		VCircleEvent ^VNode::CircleCheckDataNode(VDataNode ^n, double ys)
		{
			VDataNode ^l = LeftDataNode(n);
			VDataNode ^r = RightDataNode(n);
			if (l == nullptr || r == nullptr || l->DataPoint == r->DataPoint || l->DataPoint == n->DataPoint || n->DataPoint == r->DataPoint)
			{
				return nullptr;
			}
			if (MathTools::Ccw(l->DataPoint.X, l->DataPoint.Y, n->DataPoint.X, n->DataPoint.Y, r->DataPoint.X, r->DataPoint.Y, false) <= 0)
			{
				return nullptr;
			}
			Vector2 center = Fortune::CircumCircleCenter(l->DataPoint, n->DataPoint, r->DataPoint);
			VCircleEvent ^vc = gcnew VCircleEvent();
			vc->NodeN = n;
			vc->NodeL = l;
			vc->NodeR = r;
			vc->Center = center;
			vc->Valid = true;
			if (vc->Y >= ys)
			{
				return vc;
			}
			return nullptr;
		}

		void VNode::CleanUpTree(VNode ^Root)
		{
			if (dynamic_cast<VDataNode^>(Root) != nullptr)
			{
				return;
			}
			VEdgeNode ^ve = dynamic_cast<VEdgeNode^>(Root);
			if (ve != nullptr)
			{
				while (ve->Edge->VVertexB == Fortune::VVUnkown)
				{
					ve->Edge->AddVertex(Fortune::VVInfinite);
				}
				if (ve->Flipped)
				{
					Vector2 t = ve->Edge->LeftData;
					ve->Edge->LeftData = ve->Edge->RightData;
					ve->Edge->RightData = t;
				}
				ve->Edge->Done = true;
			}
			CleanUpTree(Root->Left);
			CleanUpTree(Root->Right);
		}

		VDataNode::VDataNode(Vector2 dp)
		{
			DataPoint = dp;
		}

		VEdgeNode::VEdgeNode(VoronoiEdge ^e, bool flipped)
		{
			Edge = e;
			Flipped = flipped;
		}

		double VEdgeNode::Cut(double ys, double x)
		{
			if (!Flipped)
			{
				return x - Fortune::ParabolicCut(Edge->LeftData.X, Edge->LeftData.Y, Edge->RightData.X, Edge->RightData.Y, ys);
			}
			return x - Fortune::ParabolicCut(Edge->RightData.X, Edge->RightData.Y, Edge->LeftData.X, Edge->LeftData.Y, ys);
		}
	}
}
