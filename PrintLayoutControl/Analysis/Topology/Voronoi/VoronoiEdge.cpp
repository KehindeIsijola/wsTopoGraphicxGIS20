#include "VoronoiEdge.h"

using namespace System;
namespace MapWindow
{
	namespace Analysis
	{

		void VoronoiEdge::AddVertex(Vector2 v)
		{
			if (VVertexA == Fortune::VVUnkown)
			{
				VVertexA = v;
			}
			else if (VVertexB == Fortune::VVUnkown)
			{
				VVertexB = v;
			}
			else
			{
				throw gcnew Exception("Tried to add third vertex!");
			}
		}

		bool VoronoiEdge::IsInfinite::get()
		{
			return VVertexA == Fortune::VVInfinite && VVertexB == Fortune::VVInfinite;
		}

		bool VoronoiEdge::IsPartlyInfinite::get()
		{
			return VVertexA == Fortune::VVInfinite || VVertexB == Fortune::VVInfinite;
		}

		Vector2 VoronoiEdge::FixedPoint::get()
		{
			if (IsInfinite)
			{
				return (LeftData + RightData) * 0.5;
			}
			if (VVertexA != Fortune::VVInfinite)
			{
				return VVertexA;
			}
			return VVertexB;
		}

		Vector2 VoronoiEdge::DirectionVector::get()
		{
			if (!IsPartlyInfinite)
			{
				return (VVertexB - VVertexA) * (1.0 / VVertexA.Distance(VVertexB));
			}
			if (LeftData.X == RightData.X)
			{
				if (LeftData.Y < RightData.Y)
				{
					return Vector2(-1, 0);
				}
				return Vector2(1, 0);
			}
			Vector2 erg = Vector2(-(RightData.Y - LeftData.Y) / (RightData.X - LeftData.X), 1);
			if (RightData.X < LeftData.X)
			{
				erg = erg * -1;
			}
			erg = erg * (1.0 / Math::Sqrt(erg.SquaredLength));
			return erg;
		}

		double VoronoiEdge::Length::get()
		{
			if (IsPartlyInfinite)
			{
				return double::PositiveInfinity;
			}
			return VVertexA.Distance(VVertexB);
		}
	}
}
