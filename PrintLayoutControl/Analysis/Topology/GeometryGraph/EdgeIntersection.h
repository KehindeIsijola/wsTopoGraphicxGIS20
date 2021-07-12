#pragma once

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The basic module for MapWindow version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/  Alternately, you can access an earlier version of this content from
// the Net Topology Suite, which is protected by the GNU Lesser Public License
// http://www.gnu.org/licenses/lgpl.html and the sourcecode for the Net Topology Suite
// can be obtained here: http://sourceforge.net/projects/nts.
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from the Net Topology Suite
//
// The Initial Developer to integrate this code into MapWindow 6.0 is Ted Dunsford.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace System::IO;

using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace GeometriesGraph
	{
		/// <summary> 
		/// An EdgeIntersection represents a point on an
		/// edge which intersects with another edge.
		/// The intersection may either be a single point, or a line segment
		/// (in which case this point is the start of the line segment)
		/// The label attached to this intersection point applies to
		/// the edge from this point forwards, until the next
		/// intersection or the end of the edge.
		/// The intersection point must be precise.
		/// </summary>
		public ref class EdgeIntersection : IComparable
		{
		private:
			Coordinate ^coordinate;

			/// <summary>
			/// The point of intersection.
			/// </summary>
		public:
			property Coordinate ^Coordinate
			{
				virtual Coordinate ^get();
				virtual void set(Coordinate ^value);
			}

		private:
			int segmentIndex = 0;

			/// <summary>
			/// The index of the containing line segment in the parent edge.
			/// </summary>
		public:
			property int SegmentIndex
			{
				virtual int get();
				virtual void set(int value);
			}

		private:
			double dist = 0;

			/// <summary>
			/// The edge distance of this point along the containing line segment.
			/// </summary>
		public:
			property double Distance
			{
				virtual double get();
				virtual void set(double value);
			}

			/// <summary>
			/// 
			/// </summary>
			/// <param name="coord"></param>
			/// <param name="segmentIndex"></param>
			/// <param name="dist"></param>
			EdgeIntersection(Coordinate ^coord, int segmentIndex, double dist);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="obj"></param>
			/// <returns></returns>
			virtual int CompareTo(Object ^obj);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="segmentIndex"></param>
			/// <param name="dist"></param>
			/// <returns>
			/// -1 this EdgeIntersection is located before the argument location,
			/// 0 this EdgeIntersection is at the argument location,
			/// 1 this EdgeIntersection is located after the argument location.
			/// </returns>
			virtual int Compare(int segmentIndex, double dist);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="maxSegmentIndex"></param>
			/// <returns></returns>
			virtual bool IsEndPoint(int maxSegmentIndex);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="outstream"></param>
			virtual void Write(StreamWriter ^outstream);
		};
	}
}
