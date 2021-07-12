#include "Coordinate.h"

#include "CoordinateArrays.h"
#include "CoordinateList.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		Coordinate ^CoordinateArrays::PointNotInList(array<Coordinate^> ^testPts, array<Coordinate^> ^pts)
		{
			for (int i = 0; i < testPts->Length; i++)
			{
				Coordinate ^testPt = testPts[i];
				if (IndexOf(testPt, pts) < 0)
				{
					return testPt;
				}
			}
			return nullptr;
		}

		int CoordinateArrays::Compare(array<Coordinate^> ^pts1, array<Coordinate^> ^pts2)
		{
			int i = 0;
			while (i < pts1->Length && i < pts2->Length)
			{
				int compare = pts1[i]->CompareTo(pts2[i]);
				if (compare != 0)
				{
					return compare;
				}
				i++;
			}

			// handle situation when arrays are of different length
			if (i < pts2->Length)
			{
				return -1;
			}
			if (i < pts1->Length)
			{
				return 1;
			}

			return 0;
		}

		int CoordinateArrays::IncreasingDirection(IList<Coordinate^> ^pts)
		{
			for (int i = 0; i < pts->Count / 2; i++)
			{
				int j = pts->Count - 1 - i;
				// skip equal points on both ends
				int comp = pts[i]->CompareTo(pts[j]);
				if (comp != 0)
				{
					return comp;
				}
			}
			// array must be a palindrome - defined to be in positive direction
			return 1;
		}

		bool CoordinateArrays::IsEqualReversed(array<Coordinate^> ^pts1, array<Coordinate^> ^pts2)
		{
			for (int i = 0; i < pts1->Length; i++)
			{
				Coordinate ^p1 = pts1[i];
				Coordinate ^p2 = pts2[pts1->Length - i - 1];
				if (p1->CompareTo(p2) != 0)
				{
					return false;
				}
			}
			return true;
		}

		array<Coordinate^> ^CoordinateArrays::CopyDeep(array<Coordinate^> ^coordinates)
		{
			array<Coordinate^> ^copy = gcnew array<Coordinate^>(coordinates->Length);
			for (int i = 0; i < coordinates->Length; i++)
			{
				copy[i] = gcnew Coordinate(coordinates[i]);
			}
			return copy;
		}

		array<Coordinate^> ^CoordinateArrays::ToCoordinateArray(IList ^coordList)
		{
			List<Coordinate^> ^tempList = gcnew List<Coordinate^>(coordList->Count);
			for each (Coordinate ^coord in coordList)
			{
				tempList->Add(coord);
			}
			return tempList->ToArray();
		}

		array<Coordinate^> ^CoordinateArrays::ToCoordinateArray(IList<Coordinate^> ^coordList)
		{
			List<Coordinate^> ^tempList = gcnew List<Coordinate^>(coordList->Count);
			for each (Coordinate ^coord in coordList)
			{
				tempList->Add(coord);
			}
			return tempList->ToArray();
		}

		bool CoordinateArrays::HasRepeatedPoints(IEnumerable<Coordinate^> ^coords)
		{
		  Coordinate ^previous = nullptr;
		  for each (auto coord in coords)
		  {
			  if (coord->Equals(previous))
			  {
				  return true;
			  }
			  previous = coord;
		  }
		  return false;
		}

		array<Coordinate^> ^CoordinateArrays::AtLeastNCoordinatesOrNothing(int n, array<Coordinate^> ^c)
		{
		  return (c->Length >= n) ? (c) : (gcnew array<Coordinate^> { });
		}

		IList<Coordinate^> ^CoordinateArrays::RemoveRepeatedPoints(IList<Coordinate^> ^coords)
		{
		  if (!HasRepeatedPoints(coords))
		  {
			  return coords;
		  }
		  CoordinateList ^coordList = gcnew CoordinateList(coords, false);
		  return coordList;
		}

		void CoordinateArrays::Reverse(array<Coordinate^> ^coord)
		{
		  // This implementation uses FCL capabilities
		  Array::Reverse(coord);

		  /* Old code from JTS
		  int last = coord.Length - 1;
		  int mid = last / 2;
		  for (int i = 0; i <= mid; i++)
		  {
		      Coordinate tmp = coord[i];
		      coord[i] = coord[last - i];
		      coord[last - i] = tmp;
		  }
		  */
		}

		bool CoordinateArrays::Equals(array<Coordinate^> ^coord1, array<Coordinate^> ^coord2)
		{
		  if (coord1 == coord2)
		  {
			  return true;
		  }
		  if (coord1 == nullptr || coord2 == nullptr)
		  {
			  return false;
		  }
		  if (coord1->Length != coord2->Length)
		  {
			  return false;
		  }
		  for (int i = 0; i < coord1->Length; i++)
		  {
			  if (!coord1[i]->Equals(coord2[i]))
			  {
				  return false;
			  }
		  }
		  return true;
		}

		int CoordinateArrays::ForwardComparator::Compare(array<Coordinate^> ^pts1, array<Coordinate^> ^pts2)
		{
			return CoordinateArrays::Compare(pts1, pts2);
		}

		int CoordinateArrays::BidirectionalComparator::Compare(array<Coordinate^> ^pts1, array<Coordinate^> ^pts2)
		{
			if (pts1->Length < pts2->Length)
			{
				return -1;
			}
			if (pts1->Length > pts2->Length)
			{
				return 1;
			}

			if (pts1->Length == 0)
			{
				return 0;
			}

			int forwardComp = CoordinateArrays::Compare(pts1, pts2);
			bool isEqualRev = IsEqualReversed(pts1, pts2);
			if (isEqualRev)
			{
				return 0;
			}

			return forwardComp;
		}

		int CoordinateArrays::BidirectionalComparator::OLDcompare(array<Coordinate^> ^pts1, array<Coordinate^> ^pts2)
		{
			if (pts1->Length < pts2->Length)
			{
				return -1;
			}
			if (pts1->Length > pts2->Length)
			{
				return 1;
			}

			if (pts1->Length == 0)
			{
				return 0;
			}

			int dir1 = IncreasingDirection(pts1);
			int dir2 = IncreasingDirection(pts2);

			int i1 = dir1 > 0 ? 0 : pts1->Length - 1;
			int i2 = dir2 > 0 ? 0 : pts1->Length - 1;

			for (int i = 0; i < pts1->Length; i++)
			{
				int comparePt = pts1[i1]->CompareTo(pts2[i2]);
				if (comparePt != 0)
				{
					return comparePt;
				}
				i1 += dir1;
				i2 += dir2;
			}
			return 0;
		}

		bool CoordinateArrays::Equals(array<Coordinate^> ^coord1, array<Coordinate^> ^coord2, IComparer<array<Coordinate^>^> ^coordinateComparer)
		{
			if (coord1 == coord2)
			{
				return true;
			}
			if (coord1 == nullptr || coord2 == nullptr)
			{
				return false;
			}
			if (coord1->Length != coord2->Length)
			{
				return false;
			}
			// for (int i = 0; i < coord1.Length; i++)            
			if (coordinateComparer->Compare(coord1, coord2) != 0)
			{
				return false;
			}
			return true;
		}

		Coordinate ^CoordinateArrays::MinCoordinate(array<Coordinate^> ^coordinates)
		{
		  Coordinate ^minCoord = nullptr;
		  for (int i = 0; i < coordinates->Length; i++)
		  {
			  if (minCoord == nullptr || minCoord->CompareTo(coordinates[i]) > 0)
			  {
				  minCoord = coordinates[i];
			  }
		  }
		  return minCoord;
		}

		void CoordinateArrays::Scroll(array<Coordinate^> ^coordinates, Coordinate ^firstCoordinate)
		{
		  int i = IndexOf(firstCoordinate, coordinates);
		  if (i < 0)
		  {
			  return;
		  }
		  array<Coordinate^> ^newCoordinates = gcnew array<Coordinate^>(coordinates->Length);
		  Array::Copy(coordinates, i, newCoordinates, 0, coordinates->Length - i);
		  Array::Copy(coordinates, 0, newCoordinates, coordinates->Length - i, i);
		  Array::Copy(newCoordinates, 0, coordinates, 0, coordinates->Length);
		}

		int CoordinateArrays::IndexOf(Coordinate ^coordinate, array<Coordinate^> ^coordinates)
		{
		  for (int i = 0; i < coordinates->Length; i++)
		  {
			  if (coordinate->Equals(coordinates[i]))
			  {
				  return i;
			  }
		  }
		  return -1;
		}

		array<Coordinate^> ^CoordinateArrays::Extract(array<Coordinate^> ^pts, int start, int end)
		{
			// Code using FLC features
			int len = end - start + 1;
			array<Coordinate^> ^extractPts = gcnew array<Coordinate^>(len);
			Array::Copy(pts, start, extractPts, 0, len);

			/* Original JTS code
			int iPts = 0;
			for (int i = start; i <= end; i++)
			    extractPts[iPts++] = pts[i];            
			*/
			return extractPts;
		}
	}
}
