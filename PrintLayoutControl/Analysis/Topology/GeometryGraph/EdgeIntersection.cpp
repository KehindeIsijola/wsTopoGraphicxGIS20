#include "EdgeIntersection.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace System::IO;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace GeometriesGraph
	{

		Coordinate ^EdgeIntersection::Coordinate::get()
		{
			return coordinate;
		}

		void EdgeIntersection::Coordinate::set(Coordinate ^value)
		{
			coordinate = value;
		}

		int EdgeIntersection::SegmentIndex::get()
		{
			return segmentIndex;
		}

		void EdgeIntersection::SegmentIndex::set(int value)
		{
			segmentIndex = value;
		}

		double EdgeIntersection::Distance::get()
		{
			return dist;
		}

		void EdgeIntersection::Distance::set(double value)
		{
			dist = value;
		}

		EdgeIntersection::EdgeIntersection(Coordinate ^coord, int segmentIndex, double dist)
		{
			this->coordinate = gcnew Coordinate(coord);
			this->segmentIndex = segmentIndex;
			this->dist = dist;
		}

		int EdgeIntersection::CompareTo(Object ^obj)
		{
			EdgeIntersection ^other = safe_cast<EdgeIntersection^>(obj);
			return Compare(other->SegmentIndex, other->Distance);
		}

		int EdgeIntersection::Compare(int segmentIndex, double dist)
		{
			if (this->SegmentIndex < segmentIndex)
			{
				return -1;
			}
			if (this->SegmentIndex > segmentIndex)
			{
				return 1;
			}
			if (this->Distance < dist)
			{
				return -1;
			}
			if (this->Distance > dist)
			{
				return 1;
			}
			return 0;
		}

		bool EdgeIntersection::IsEndPoint(int maxSegmentIndex)
		{
			if (SegmentIndex == 0 && Distance == 0.0)
			{
				return true;
			}
			if (SegmentIndex == maxSegmentIndex)
			{
				return true;
			}
			return false;
		}

		void EdgeIntersection::Write(StreamWriter ^outstream)
		{
			outstream->Write(Coordinate);
			outstream->Write(" seg # = " + SegmentIndex);
			outstream->WriteLine(" dist = " + Distance);
		}
	}
}
