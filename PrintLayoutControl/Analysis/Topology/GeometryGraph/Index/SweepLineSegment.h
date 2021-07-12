#pragma once

using namespace System;

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace GeometriesGraph { ref class Edge; } }
namespace MapWindow { namespace GeometriesGraph { namespace Index { ref class SegmentIntersector; } } }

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

using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace GeometriesGraph
	{
		namespace Index
		{
			/// <summary>
			/// 
			/// </summary>
			public ref class SweepLineSegment
			{
			private:
				initonly Edge ^_edge;
				initonly IList<Coordinate^> ^_pts;
				initonly int _ptIndex;

				/// <summary>
				/// 
				/// </summary>
				/// <param name="edge"></param>
				/// <param name="ptIndex"></param>
			public:
				SweepLineSegment(Edge ^edge, int ptIndex);

				/// <summary>
				/// 
				/// </summary>
				property double MinX
				{
					virtual double get();
				}

				/// <summary>
				/// 
				/// </summary>
				property double MaxX
				{
					virtual double get();
				}

				/// <summary>
				/// 
				/// </summary>
				/// <param name="ss"></param>
				/// <param name="si"></param>
				virtual void ComputeIntersections(SweepLineSegment ^ss, SegmentIntersector ^si);
			};
		}
	}
}
