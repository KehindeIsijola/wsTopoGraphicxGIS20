#pragma once

#include "NodeBase.h"
#include "Node.h"
#include "IntervalSize.h"
#include "/TopoGraphicxGIS20/PrintLayoutControl/Geometries/Envelope.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Analysis { namespace Topology { namespace Index { namespace Quadtree { ref class Node; } } } } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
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
// The Initial Developer to integrate this code into TopoGraphicxGIS 6.0 is Ted Dunsford.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections;
using namespace System::Text;

using namespace TopoGraphicxGIS::Analysis::Topology::Utilities;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Index
			{
				namespace Quadtree
				{
					/// <summary>
					/// QuadRoot is the root of a single Quadtree.  
					/// It is centred at the origin,
					/// and does not have a defined extent.
					/// </summary>
					public ref class Root : NodeBase
					{
						// the singleton root quad is centred at the origin.
					private:
						static initonly Coordinate ^origin = gcnew Coordinate(0.0, 0.0);

						/// <summary>
						/// 
						/// </summary>
					public:
						Root();

						/// <summary> 
						/// Insert an item into the quadtree this is the root of.
						/// </summary>
						virtual void Insert(Envelope ^itemEnv, Object ^item);

						/// <summary> 
						/// Insert an item which is known to be contained in the tree rooted at
						/// the given QuadNode root.  Lower levels of the tree will be created
						/// if necessary to hold the item.
						/// </summary>
					private:
						void InsertContained(Node ^tree, Envelope ^itemEnv, Object ^item);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="searchEnv"></param>
						/// <returns></returns>
					protected:
						virtual bool IsSearchMatch(Envelope ^searchEnv) override;
					};
				}
			}
		}
	}
}
