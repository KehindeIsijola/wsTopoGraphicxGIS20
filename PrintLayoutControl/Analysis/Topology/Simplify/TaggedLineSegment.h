#pragma once

using namespace System;
using namespace System::Collections;
using namespace System::Text;

using namespace MapWindow::Geometries;

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Simplify
			{
				/// <summary>
				/// A LineSegment which is tagged with its location in a <c>Geometry</c>.
				/// Used to index the segments in a point and recover the segment locations
				/// from the index.
				/// </summary>
				public ref class TaggedLineSegment : LineSegment
				{
				private:
					IGeometry ^parent;
					int index = 0;

					/// <summary>
					/// 
					/// </summary>
					/// <param name="p0"></param>
					/// <param name="p1"></param>
					/// <param name="parent"></param>
					/// <param name="index"></param>
				public:
					TaggedLineSegment(Coordinate ^p0, Coordinate ^p1, IGeometry ^parent, int index);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="p0"></param>
					/// <param name="p1"></param>
					TaggedLineSegment(Coordinate ^p0, Coordinate ^p1);

					/// <summary>
					/// 
					/// </summary>
					property IGeometry ^Parent
					{
						virtual IGeometry ^get();
					}

					/// <summary>
					/// 
					/// </summary>
					property int Index
					{
						virtual int get();
					}
				};
			}
		}
	}
}
