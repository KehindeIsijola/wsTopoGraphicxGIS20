#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Noding { namespace Snapround { ref class HotPixelSnapAction; } } } } }
namespace MapWindow { namespace Analysis { namespace Topology { namespace Noding { ref class SegmentString; } } } }
namespace MapWindow { namespace Analysis { namespace Topology { namespace Noding { namespace Snapround { ref class HotPixel; } } } } }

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

using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Geometries;
using namespace MapWindow::Analysis::Topology::Index;
using namespace MapWindow::Analysis::Topology::Index::Chain;
using namespace MapWindow::Analysis::Topology::Index::Strtree;

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Noding
			{
				namespace Snapround
				{

					/// <summary>
					/// "Snaps" all <see cref="SegmentString" />s in a <see cref="ISpatialIndex" /> containing
					/// <see cref="MonotoneChain" />s to a given <see cref="HotPixel" />.
					/// </summary>
					public ref class MCIndexPointSnapper
					{

						/// <summary>
						/// 
						/// </summary>
						// Public in java code... temporary modified for "safe assembly" in Sql2005
					internal:
						static int numberSnaps = 0;

					private:
						IList ^monoChains = nullptr;
						STRtree ^index = nullptr;

						/// <summary>
						/// Initializes a new instance of the <see cref="MCIndexPointSnapper"/> class.
						/// </summary>
						/// <param name="monoChains"></param>
						/// <param name="index"></param>
					public:
						MCIndexPointSnapper(IList ^monoChains, ISpatialIndex ^index);

						/// <summary>
						/// 
						/// </summary>
					private:
						ref class QueryVisitor : IItemVisitor
						{
						private:
							Envelope ^env = nullptr;
							HotPixelSnapAction ^action = nullptr;

							/// <summary>
							/// 
							/// </summary>
							/// <param name="env"></param>
							/// <param name="action"></param>
						public:
							QueryVisitor(Envelope ^env, HotPixelSnapAction ^action);

							/// <summary>
							/// </summary>
							/// <param name="item"></param>
							virtual void VisitItem(Object ^item) sealed;
						};

						/// <summary>
						/// Snaps (nodes) all interacting segments to this hot pixel.
						/// The hot pixel may represent a vertex of an edge,
						/// in which case this routine uses the optimization
						/// of not noding the vertex itself
						/// </summary>
						/// <param name="hotPixel">The hot pixel to snap to.</param>
						/// <param name="parentEdge">The edge containing the vertex, if applicable, or <c>null</c>.</param>
						/// <param name="vertexIndex"></param>
						/// <returns><c>true</c> if a node was added for this pixel.</returns>
					public:
						bool Snap(HotPixel ^hotPixel, SegmentString ^parentEdge, int vertexIndex);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="hotPixel"></param>
						/// <returns></returns>
						bool Snap(HotPixel ^hotPixel);

						/// <summary>
						/// 
						/// </summary>
					public:
						ref class HotPixelSnapAction : MonotoneChainSelectAction
						{
						private:
							HotPixel ^hotPixel = nullptr;
							SegmentString ^parentEdge = nullptr;
							int vertexIndex = 0;
							bool isNodeAdded = false;

							/// <summary>
							/// Initializes a new instance of the <see cref="HotPixelSnapAction"/> class.
							/// </summary>
							/// <param name="hotPixel"></param>
							/// <param name="parentEdge"></param>
							/// <param name="vertexIndex"></param>
						public:
							HotPixelSnapAction(HotPixel ^hotPixel, SegmentString ^parentEdge, int vertexIndex);

							/// <summary>
							/// 
							/// </summary>
							property bool IsNodeAdded
							{
								bool get();
							}

							/// <summary>
							/// 
							/// </summary>
							/// <param name="mc"></param>
							/// <param name="startIndex"></param>
							virtual void Select(MonotoneChain ^mc, int startIndex) override;

						};

					};
				}
			}
		}
	}
}
