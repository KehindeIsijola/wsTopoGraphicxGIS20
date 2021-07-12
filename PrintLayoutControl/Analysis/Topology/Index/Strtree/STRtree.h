#pragma once

#include "../ISpatialIndex.h"
#include "AbstractSTRtree.h"
#include "AbstractNode.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Index { namespace Strtree { ref class AbstractNode; } } } } }
namespace MapWindow { namespace Analysis { namespace Topology { namespace Index { ref class IItemVisitor; } } } }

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
using namespace MapWindow::Analysis::Topology::Utilities;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Index
			{
				namespace Strtree
				{
					/// <summary>  
					/// A query-only R-tree created using the Sort-Tile-Recursive (STR) algorithm.
					/// For two-dimensional spatial data. 
					/// The STR packed R-tree is simple to implement and maximizes space
					/// utilization; that is, as many leaves as possible are filled to capacity.
					/// Overlap between nodes is far less than in a basic R-tree. However, once the
					/// tree has been built (explicitly or on the first call to #query), items may
					/// not be added or removed. 
					/// Described in: P. Rigaux, Michel Scholl and Agnes Voisard. Spatial Databases With
					/// Application To GIS. Morgan Kaufmann, San Francisco, 2002.
					/// </summary>
					public ref class STRtree : AbstractSTRtree, ISpatialIndex
					{
						/// <summary>
						/// 
						/// </summary>        
					private:
						ref class AnonymousXComparerImpl : IComparer
						{
						private:
							STRtree ^container = nullptr;

							/// <summary>
							/// 
							/// </summary>
							/// <param name="container"></param>
						public:
							AnonymousXComparerImpl(STRtree ^container);

							/// <summary>
							/// 
							/// </summary>
							/// <param name="o1"></param>
							/// <param name="o2"></param>
							/// <returns></returns>
							virtual int Compare(Object ^o1, Object ^o2) sealed;
						};

						/// <summary>
						/// 
						/// </summary>
					private:
						ref class AnonymousYComparerImpl : IComparer
						{
						private:
							STRtree ^container = nullptr;

							/// <summary>
							/// 
							/// </summary>
							/// <param name="container"></param>
						public:
							AnonymousYComparerImpl(STRtree ^container);

							/// <summary>
							/// 
							/// </summary>
							/// <param name="o1"></param>
							/// <param name="o2"></param>
							/// <returns></returns>
							virtual int Compare(Object ^o1, Object ^o2);
						};

						/// <summary>
						/// 
						/// </summary>
					private:
						ref class AnonymousAbstractNodeImpl : AbstractNode
						{
							/// <summary>
							/// 
							/// </summary>
							/// <param name="nodeCapacity"></param>
						public:
							AnonymousAbstractNodeImpl(int nodeCapacity);

							/// <summary>
							/// 
							/// </summary>
							/// <returns></returns>
						protected:
							virtual Object ^ComputeBounds() override;
						};

						/// <summary>
						/// 
						/// </summary>
					private:
						ref class AnonymousIntersectsOpImpl : IIntersectsOp
						{
						private:
							STRtree ^container = nullptr;

							/// <summary>
							/// 
							/// </summary>
							/// <param name="container"></param>
						public:
							AnonymousIntersectsOpImpl(STRtree ^container);

							/// <summary>
							/// 
							/// </summary>
							/// <param name="aBounds"></param>
							/// <param name="bBounds"></param>
							/// <returns></returns>
							virtual bool Intersects(Object ^aBounds, Object ^bBounds);
						};

						/// <summary> 
						/// Constructs an STRtree with the default (10) node capacity.
						/// </summary>
					public:
						STRtree();

						/// <summary> 
						/// Constructs an STRtree with the given maximum number of child nodes that
						/// a node may have.
						/// </summary>
						STRtree(int nodeCapacity);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="a"></param>
						/// <param name="b"></param>
						/// <returns></returns>
					private:
						double Avg(double a, double b);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="e"></param>
						/// <returns></returns>
						double CentreX(IEnvelope ^e);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="e"></param>
						/// <returns></returns>
						double CentreY(IEnvelope ^e);

						/// <summary>
						/// Creates the parent level for the given child level. First, orders the items
						/// by the x-values of the midpoints, and groups them into vertical slices.
						/// For each slice, orders the items by the y-values of the midpoints, and
						/// group them into runs of size M (the node capacity). For each run, creates
						/// a new (parent) node.
						/// </summary>
						/// <param name="childBoundables"></param>
						/// <param name="newLevel"></param>
					protected:
						virtual IList ^CreateParentBoundables(IList ^childBoundables, int newLevel) override;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="verticalSlices"></param>
						/// <param name="newLevel"></param>
						/// <returns></returns>
					private:
						IList ^CreateParentBoundablesFromVerticalSlices(array<IList^> ^verticalSlices, int newLevel);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="childBoundables"></param>
						/// <param name="newLevel"></param>
						/// <returns></returns>
					protected:
						virtual IList ^CreateParentBoundablesFromVerticalSlice(IList ^childBoundables, int newLevel);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="childBoundables">Must be sorted by the x-value of the envelope midpoints.</param>
						/// <param name="sliceCount"></param>
						virtual array<IList^> ^VerticalSlices(IList ^childBoundables, int sliceCount);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="level"></param>
						/// <returns></returns>
						virtual AbstractNode ^CreateNode(int level) override;

						/// <summary>
						/// 
						/// </summary>
						property IIntersectsOp ^IntersectsOp
						{
							virtual IIntersectsOp ^get() override;
						}

						/// <summary>
						/// Inserts an item having the given bounds into the tree.
						/// </summary>
						/// <param name="itemEnv"></param>
						/// <param name="item"></param>
					public:
						virtual void Insert(IEnvelope ^itemEnv, Object ^item);

						/// <summary>
						/// Returns items whose bounds intersect the given envelope.
						/// </summary>
						/// <param name="searchEnv"></param>
						virtual IList ^Query(IEnvelope ^searchEnv);

						/// <summary>
						/// Returns items whose bounds intersect the given envelope.
						/// </summary>
						/// <param name="searchEnv"></param>
						/// <param name="visitor"></param>
						virtual void Query(IEnvelope ^searchEnv, IItemVisitor ^visitor);

						/// <summary> 
						/// Removes a single item from the tree.
						/// </summary>
						/// <param name="itemEnv">The Envelope of the item to remove.</param>
						/// <param name="item">The item to remove.</param>
						/// <returns><c>true</c> if the item was found.</returns>
						virtual bool Remove(IEnvelope ^itemEnv, Object ^item);

						/// <summary> 
						/// Returns the number of items in the tree.
						/// </summary>
						property int Count
						{
							virtual int get() override;
						}

						/// <summary>
						/// Returns the number of items in the tree.
						/// </summary>
						property int Depth
						{
							virtual int get() override;
						}

						/// <summary>
						/// 
						/// </summary>
						/// <returns></returns>
					protected:
						virtual IComparer ^GetComparer() override;

					};
				}
			}
		}
	}
}
