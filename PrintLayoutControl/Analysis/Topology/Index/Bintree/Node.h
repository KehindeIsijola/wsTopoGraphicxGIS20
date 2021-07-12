#pragma once

#include "NodeBase.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Index { namespace Bintree { ref class Interval; } } } } }
namespace MapWindow { namespace Analysis { namespace Topology { namespace Index { namespace Bintree { ref class NodeBase; } } } } }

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
					/// A node of a <c>Bintree</c>.
					/// </summary>
					public ref class Node : NodeBase
					{
						/// <summary>
						/// 
						/// </summary>
						/// <param name="itemInterval"></param>
						/// <returns></returns>
					public:
						static Node ^CreateNode(MapWindow::Analysis::Topology::Index::Bintree::Interval ^itemInterval);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="node"></param>
						/// <param name="addInterval"></param>
						/// <returns></returns>
						static Node ^CreateExpanded(Node ^node, MapWindow::Analysis::Topology::Index::Bintree::Interval ^addInterval);

					private:
						MapWindow::Analysis::Topology::Index::Bintree::Interval ^interval;
						double centre = 0;
						int level = 0;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="interval"></param>
						/// <param name="level"></param>
					public:
						Node(MapWindow::Analysis::Topology::Index::Bintree::Interval ^interval, int level);

						/// <summary>
						/// 
						/// </summary>
						property MapWindow::Analysis::Topology::Index::Bintree::Interval ^Interval
						{
							virtual MapWindow::Analysis::Topology::Index::Bintree::Interval ^get();
						}

						/// <summary>
						/// 
						/// </summary>
						/// <param name="itemInterval"></param>
						/// <returns></returns>
					protected:
						virtual bool IsSearchMatch(MapWindow::Analysis::Topology::Index::Bintree::Interval ^itemInterval) override;

						/// <summary>
						/// Returns the subnode containing the envelope.
						/// Creates the node if
						/// it does not already exist.
						/// </summary>
						/// <param name="searchInterval"></param>
					public:
						virtual Node ^GetNode(MapWindow::Analysis::Topology::Index::Bintree::Interval ^searchInterval);

						/// <summary>
						/// Returns the smallest existing
						/// node containing the envelope.
						/// </summary>
						/// <param name="searchInterval"></param>
						virtual NodeBase ^Find(MapWindow::Analysis::Topology::Index::Bintree::Interval ^searchInterval);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="node"></param>
						virtual void Insert(Node ^node);

						/// <summary>
						/// Get the subnode for the index.
						/// If it doesn't exist, create it.
						/// </summary>
					private:
						Node ^GetSubnode(int index);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="index"></param>
						/// <returns></returns>
						Node ^CreateSubnode(int index);
					};
				}
			}
		}
	}
}
