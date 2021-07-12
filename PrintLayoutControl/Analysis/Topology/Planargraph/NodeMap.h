#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Planargraph { ref class Node; } } } }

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
using namespace System::Diagnostics;
using namespace System::Text;

using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Planargraph
			{
				/// <summary>
				/// A map of <c>Node</c>s, indexed by the coordinate of the node.
				/// </summary>   
				public ref class NodeMap
				{
				private:
					IDictionary ^nodeMap = gcnew SortedList();

					/// <summary>
					/// Constructs a NodeMap without any Nodes.
					/// </summary>
				public:
					NodeMap();

					/// <summary>
					/// Adds a node to the map, replacing any that is already at that location.
					/// </summary>
					/// <param name="n"></param>
					/// <returns>The added node.</returns>
					virtual Node ^Add(Node ^n);

					/// <summary>
					/// Removes the Node at the given location, and returns it (or null if no Node was there).
					/// </summary>
					/// <param name="pt"></param>
					/// <returns></returns>
					virtual Node ^Remove(Coordinate ^pt);

					/// <summary>
					/// Returns the Node at the given location, or null if no Node was there.
					/// </summary>
					/// <param name="coord"></param>
					/// <returns></returns>
					virtual Node ^Find(Coordinate ^coord);

					/// <summary>
					/// Returns an Iterator over the Nodes in this NodeMap, sorted in ascending order
					/// by angle with the positive x-axis.
					/// </summary>
					virtual IEnumerator ^GetEnumerator();

					/// <summary>
					/// Returns the Nodes in this NodeMap, sorted in ascending order
					/// by angle with the positive x-axis.
					/// </summary>
					property ICollection ^Values
					{
						virtual ICollection ^get();
					}
				};
			}
		}
	}
}
