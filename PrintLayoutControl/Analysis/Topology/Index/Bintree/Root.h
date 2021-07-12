#pragma once

#include "NodeBase.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Index { namespace Bintree { ref class Interval; } } } } }
namespace MapWindow { namespace Analysis { namespace Topology { namespace Index { namespace Bintree { ref class Node; } } } } }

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

using namespace MapWindow::Analysis::Topology::Index::Quadtree;
using namespace MapWindow::Analysis::Topology::Utilities;

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Index
			{
				namespace Bintree
				{
					/// <summary> 
					/// The root node of a single <c>Bintree</c>.
					/// It is centred at the origin,
					/// and does not have a defined extent.
					/// </summary>
					public ref class Root : NodeBase
					{
						// the singleton root node is centred at the origin.
					private:
						static constexpr double origin = 0.0;

						/// <summary>
						/// 
						/// </summary>
					public:
						Root();

						/// <summary> 
						/// Insert an item into the tree this is the root of.
						/// </summary>
						/// <param name="itemInterval"></param>
						/// <param name="item"></param>
						virtual void Insert(Interval ^itemInterval, Object ^item);

						/// <summary> 
						/// Insert an item which is known to be contained in the tree rooted at
						/// the given Node.  Lower levels of the tree will be created
						/// if necessary to hold the item.
						/// </summary>
						/// <param name="tree"></param>
						/// <param name="itemInterval"></param>
						/// <param name="item"></param>
					private:
						void InsertContained(Node ^tree, Interval ^itemInterval, Object ^item);

						/// <summary>
						/// The root node matches all searches.
						/// </summary>
						/// <param name="interval"></param>
					protected:
						virtual bool IsSearchMatch(Interval ^interval) override;
					};
				}
			}
		}
	}
}
