#include "SoutherlandHodgman.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
namespace TopoGraphicxGIS
{
	namespace Map
	{

		List<System::Drawing::PointF^> ^SoutherlandHodgman::Clip(List<System::Drawing::PointF^> ^points)
		{
			List<System::Drawing::PointF^> ^result = points;
			for (int direction = 0; direction < 4; direction++)
			{
				result = ClipDirection(result, direction);
			}

			return result;
		}

		List<System::Drawing::PointF^> ^SoutherlandHodgman::ClipDirection(List<System::Drawing::PointF^> ^points, int direction)
		{
			bool inside;
			bool previousInside = true;
			List<System::Drawing::PointF^> ^result = gcnew List<System::Drawing::PointF^>();
			System::Drawing::PointF ^previous = System::Drawing::PointF::Empty;
			for each (System::Drawing::PointF ^point in points)
			{
				inside = IsInside(point, direction);
				if (previousInside && inside)
				{
					// both points are inside, so simply add the current point
					result->Add(point);
					previous = point;
				}
				if (previousInside && inside == false)
				{
					if (previous->IsEmpty == false)
					{
						// crossing the boundary going out, so insert the intersection instead
						previous = BoundIntersection(previous, point, direction);
						result->Add(previous);
					}
					else
					{
						previous = point;
					}
				}
				if (previousInside == false && inside)
				{
					// crossing the boundary going in, so insert the intersection AND the new point
					result->Add(BoundIntersection(previous, point, direction));
					result->Add(point);
					previous = point;
				}
				if (previousInside == false && inside == false)
				{
					previous = point;
				}

				previousInside = inside;
			}
			// be sure to close the polygon if it is not closed
			if (result != nullptr && result->Count > 0)
			{
				if (result[0]->X != result[result->Count - 1]->X || result[0]->Y != result[result->Count - 1]->Y)
				{
					result->Add(gcnew PointF(result[0]->X, result[0]->Y));
				}
			}
			return result;
		}

		bool SoutherlandHodgman::IsInside(System::Drawing::PointF ^point, int direction)
		{
			switch (direction)
			{
				case BoundRight:
					if (point->X <= DrawingBounds->Right)
					{
						return true;
					}
					return false;
				case BoundLeft:
					if (point->X >= DrawingBounds->Left)
					{
						return true;
					}
					return false;
				case BoundTop:
					if (point->Y >= DrawingBounds->Top)
					{
						return true;
					}
					return false;
				case BoundBottom:
					if (point->Y <= DrawingBounds->Bottom)
					{
						return true;
					}
					return false;
			}
			return false;
		}

		System::Drawing::PointF ^SoutherlandHodgman::BoundIntersection(System::Drawing::PointF ^start, System::Drawing::PointF ^end, int direction)
		{
			System::Drawing::PointF ^result = gcnew System::Drawing::PointF();
			switch (direction)
			{
				case BoundRight:
					result->X = DrawingBounds->Right;
					result->Y = start->Y + (end->Y - start->Y) * (DrawingBounds->Right - start->X) / (end->X - start->X);
					break;
				case BoundLeft:
					result->X = DrawingBounds->Left;
					result->Y = start->Y + (end->Y - start->Y) * (DrawingBounds->Left - start->X) / (end->X - start->X);
					break;
				case BoundTop:
					result->Y = DrawingBounds->Top;
					result->X = start->X + (end->X - start->X) * (DrawingBounds->Top - start->Y) / (end->Y - start->Y);
					break;
				case BoundBottom:
					result->Y = DrawingBounds->Bottom;
					result->X = start->X + (end->X - start->X) * (DrawingBounds->Bottom - start->Y) / (end->Y - start->Y);
					break;
			}
			return result;
		}

		List<array<double>^> ^SoutherlandHodgman::Clip(List<array<double>^> ^vertexValues)
		{
			List<array<double>^> ^result = vertexValues;
			for (int direction = 0; direction < 4; direction++)
			{
				result = ClipDirection(result, direction);
			}

			return result;
		}

		List<array<double>^> ^SoutherlandHodgman::ClipDirection(List<array<double>^> ^points, int direction)
		{
			bool inside;
			bool previousInside = true;
			List<array<double>^> ^result = gcnew List<array<double>^>();
			array<double> ^previous = gcnew array<double>(2);
			bool isFirst = true;
			for each (array<double> ^point in points)
			{
				inside = IsInside(point, direction);
				if (previousInside && inside)
				{
					// both points are inside, so simply add the current point
					result->Add(point);
					previous = point;
				}
				if (previousInside && inside == false)
				{
					if (isFirst == false)
					{
						// crossing the boundary going out, so insert the intersection instead
						previous = BoundIntersection(previous, point, direction);
						result->Add(previous);
					}
					else
					{
						previous = point;
					}
				}
				if (previousInside == false && inside)
				{
					// crossing the boundary going in, so insert the intersection AND the new point
					result->Add(BoundIntersection(previous, point, direction));
					result->Add(point);
					previous = point;
				}
				if (previousInside == false && inside == false)
				{
					previous = point;
				}
				isFirst = false;
				previousInside = inside;
			}
			// be sure to close the polygon if it is not closed
			if (result != nullptr && result->Count > 0)
			{
				if (result[0][X] != result[result->Count - 1][X] || result[0][Y] != result[result->Count - 1][Y])
				{
					result->Add(gcnew array<double>{result[0][X], result[0][Y]});
				}
			}
			return result;
		}

		bool SoutherlandHodgman::IsInside(array<double> ^point, int direction)
		{
			switch (direction)
			{
				case BoundRight:
					if (point[X] <= DrawingBounds->Right)
					{
						return true;
					}
					return false;
				case BoundLeft:
					if (point[X] >= DrawingBounds->Left)
					{
						return true;
					}
					return false;
				case BoundTop:
					if (point[Y] >= DrawingBounds->Top)
					{
						return true;
					}
					return false;
				case BoundBottom:
					if (point[Y] <= DrawingBounds->Bottom)
					{
						return true;
					}
					return false;
			}
			return false;
		}

		array<double> ^SoutherlandHodgman::BoundIntersection(array<double> ^start, array<double> ^end, int direction)
		{
			array<double> ^result = gcnew array<double>(2);
			switch (direction)
			{
				case BoundRight:
					result[X] = DrawingBounds->Right;
					result[Y] = start[Y] + (end[Y] - start[Y]) * (DrawingBounds->Right - start[X]) / (end[X] - start[X]);
					break;
				case BoundLeft:
					result[X] = DrawingBounds->Left;
					result[Y] = start[Y] + (end[Y] - start[Y]) * (DrawingBounds->Left - start[X]) / (end[X] - start[X]);
					break;
				case BoundTop:
					result[Y] = DrawingBounds->Top;
					result[X] = start[X] + (end[X] - start[X]) * (DrawingBounds->Top - start[Y]) / (end[Y] - start[Y]);
					break;
				case BoundBottom:
					result[Y] = DrawingBounds->Bottom;
					result[X] = start[X] + (end[X] - start[X]) * (DrawingBounds->Bottom - start[Y]) / (end[Y] - start[Y]);
					break;
			}
			return result;
		}
	}
}
