#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Index { namespace Bintree { ref class Interval; } } } } }
namespace MapWindow { namespace Analysis { namespace Topology { namespace Index { namespace Bintree { ref class Root; } } } } }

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
					/// An <c>BinTree</c> (or "Binary Interval Tree")
					/// is a 1-dimensional version of a quadtree.
					/// It indexes 1-dimensional intervals (which of course may
					/// be the projection of 2-D objects on an axis).
					/// It supports range searching
					/// (where the range may be a single point).
					/// This implementation does not require specifying the extent of the inserted
					/// items beforehand.  It will automatically expand to accomodate any extent
					/// of dataset.
					/// This index is different to the Interval Tree of Edelsbrunner
					/// or the Segment Tree of Bentley.
					/// </summary>
					public ref class Bintree
					{
						/// <summary>
						/// Ensure that the Interval for the inserted item has non-zero extents.
						/// Use the current minExtent to pad it, if necessary.
						/// </summary>
					public:
						static Interval ^EnsureExtent(Interval ^itemInterval, double minExtent);

					private:
						Root ^root;

						/*
						* Statistics:
						* minExtent is the minimum extent of all items
						* inserted into the tree so far. It is used as a heuristic value
						* to construct non-zero extents for features with zero extent.
						* Start with a non-zero extent, in case the first feature inserted has
						* a zero extent in both directions.  This value may be non-optimal, but
						* only one feature will be inserted with this value.
						**/
						double minExtent = 1.0;

						/// <summary>
						/// 
						/// </summary>
					public:
						Bintree();

						/// <summary>
						/// 
						/// </summary>
						property int Depth
						{
							virtual int get();
						}

						/// <summary>
						/// 
						/// </summary>
						property int Count
						{
							virtual int get();
						}

						/// <summary>
						/// Compute the total number of nodes in the tree.
						/// </summary>
						/// <returns>The number of nodes in the tree.</returns>
						property int NodeSize
						{
							virtual int get();
						}

						/// <summary>
						/// 
						/// </summary>
						/// <param name="itemInterval"></param>
						/// <param name="item"></param>
						virtual void Insert(Interval ^itemInterval, Object ^item);

						/// <summary>
						/// 
						/// </summary>
						/// <returns></returns>
						virtual IEnumerator ^GetEnumerator();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="x"></param>
						/// <returns></returns>
						virtual IList ^Query(double x);

						/// <summary>
						/// min and max may be the same value.
						/// </summary>
						/// <param name="interval"></param>
						virtual IList ^Query(Interval ^interval);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="interval"></param>
						/// <param name="foundItems"></param>
						virtual void Query(Interval ^interval, IList ^foundItems);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="interval"></param>
					private:
						void CollectStats(Interval ^interval);
					};
				}
			}
		}
	}
}
