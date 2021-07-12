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

using namespace MapWindow::GeometriesGraph;

using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Relate
				{
					/// <summary>
					/// A RelateNode is a Node that maintains a list of EdgeStubs
					/// for the edges that are incident on it.
					/// </summary>
					public ref class RelateNode : Node
					{
						/// <summary>
						/// 
						/// </summary>
						/// <param name="coord"></param>
						/// <param name="edges"></param>
					public:
						RelateNode(Coordinate ^coord, EdgeEndStar ^edges);

						/// <summary>
						/// Update the IM with the contribution for this component.
						/// A component only contributes if it has a labelling for both parent geometries.
						/// </summary>
						virtual void ComputeIM(IntersectionMatrix ^im) override;

						/// <summary>
						/// Update the IM with the contribution for the EdgeEnds incident on this node.
						/// </summary>
						/// <param name="im"></param>
						virtual void UpdateIMFromEdges(IntersectionMatrix ^im);
					};
				}
			}
		}
	}
}
