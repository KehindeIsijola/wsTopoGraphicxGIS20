#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Operation { namespace Linemerge { ref class LineMergeDirectedEdge; } } } } }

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

using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Linemerge
				{
					/// <summary>
					/// A sequence of <c>LineMergeDirectedEdge</c>s forming one of the lines that will
					/// be output by the line-merging process.
					/// </summary>
					public ref class EdgeString
					{
					private:
						IGeometryFactory ^factory;
						IList ^directedEdges = gcnew ArrayList();
						array<Coordinate^> ^coordinates = nullptr;

						/// <summary>
						/// Constructs an EdgeString with the given factory used to convert this EdgeString
						/// to a LineString.
						/// </summary>
						/// <param name="factory"></param>
					public:
						EdgeString(IGeometryFactory ^factory);

						/// <summary>
						/// Adds a directed edge which is known to form part of this line.
						/// </summary>
						/// <param name="directedEdge"></param>
						virtual void Add(LineMergeDirectedEdge ^directedEdge);

						/// <summary>
						/// 
						/// </summary>
					private:
						property array<Coordinate^> ^Coordinates
						{
							array<Coordinate^> ^get();
						}

						/// <summary>
						/// Converts this EdgeString into a LineString.
						/// </summary>
					public:
						virtual ILineString ^ToLineString();
					};
				}
			}
		}
	}
}
