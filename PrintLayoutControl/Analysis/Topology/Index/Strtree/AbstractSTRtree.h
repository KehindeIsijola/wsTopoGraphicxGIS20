#pragma once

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
					/// Base class for STRtree and SIRtree. STR-packed R-trees are described in:
					/// P. Rigaux, Michel Scholl and Agnes Voisard. Spatial Databases With
					/// Application To GIS. Morgan Kaufmann, San Francisco, 2002.
					/// <para>
					/// This implementation is based on Boundables rather than just AbstractNodes,
					/// because the STR algorithm operates on both nodes and
					/// data, both of which are treated here as Boundables.
					/// </para>
					/// </summary>
					public ref class AbstractSTRtree abstract
					{

						#pragma region Private Variables

					private:
						AbstractNode ^_root;
						bool built = false;
						ArrayList ^itemBoundables = gcnew ArrayList();
						int nodeCapacity = 0;

						#pragma endregion

						/// <returns>
						/// A test for intersection between two bounds, necessary because subclasses
						/// of AbstractSTRtree have different implementations of bounds.
						/// </returns>
					protected:
						interface class IIntersectsOp
						{
							/// <summary>
							/// For STRtrees, the bounds will be Envelopes; 
							/// for SIRtrees, Intervals;
							/// for other subclasses of AbstractSTRtree, some other class.
							/// </summary>
							/// <param name="aBounds">The bounds of one spatial object.</param>
							/// <param name="bBounds">The bounds of another spatial object.</param>                        
							/// <returns>Whether the two bounds intersect.</returns>
							bool Intersects(Object ^aBounds, Object ^bBounds);
						};




						/// <summary> 
						/// Constructs an AbstractSTRtree with the specified maximum number of child
						/// nodes that a node may have.
						/// </summary>
						/// <param name="nodeCapacity"></param>
					public:
						AbstractSTRtree(int nodeCapacity);

						/// <summary> 
						/// Creates parent nodes, grandparent nodes, and so forth up to the root
						/// node, for the data that has been inserted into the tree. Can only be
						/// called once, and thus can be called only after all of the data has been
						/// inserted into the tree.
						/// </summary>
						virtual void Build();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="level"></param>
						/// <returns></returns>
					protected:
						virtual AbstractNode ^CreateNode(int level) abstract;

						/// <summary>
						/// Sorts the childBoundables then divides them into groups of size M, where
						/// M is the node capacity.
						/// </summary>
						/// <param name="childBoundables"></param>
						/// <param name="newLevel"></param>
						virtual IList ^CreateParentBoundables(IList ^childBoundables, int newLevel);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="nodes"></param>
						/// <returns></returns>
						virtual AbstractNode ^LastNode(IList ^nodes);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="a"></param>
						/// <param name="b"></param>
						/// <returns></returns>
						virtual int CompareDoubles(double a, double b);

						/// <summary>
						/// Creates the levels higher than the given level.
						/// </summary>
						/// <param name="boundablesOfALevel">The level to build on.</param>
						/// <param name="level">the level of the Boundables, or -1 if the boundables are item
						/// boundables (that is, below level 0).</param>
						/// <returns>The root, which may be a ParentNode or a LeafNode.</returns>
					private:
						AbstractNode ^CreateHigherLevels(IList ^boundablesOfALevel, int level);

						/// <summary>
						/// 
						/// </summary>
					public:
						property AbstractNode ^Root
						{
							virtual AbstractNode ^get();
						protected:
							virtual void set(AbstractNode ^value);
						}

						/// <summary> 
						/// Returns the maximum number of child nodes that a node may have.
						/// </summary>
						property int NodeCapacity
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
						/// 
						/// </summary>
						/// <param name="node"></param>
						/// <returns></returns>
					protected:
						virtual int GetSize(AbstractNode ^node);

						/// <summary>
						/// 
						/// </summary>
					public:
						property int Depth
						{
							virtual int get();
						}

						/// <summary>
						/// 
						/// </summary>
						/// <param name="node"></param>
						/// <returns></returns>
					protected:
						virtual int GetDepth(AbstractNode ^node);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="bounds"></param>
						/// <param name="item"></param>
						virtual void Insert(Object ^bounds, Object ^item);

						/// <summary>
						/// Also builds the tree, if necessary.
						/// </summary>
						/// <param name="searchBounds"></param>
						virtual IList ^Query(Object ^searchBounds);

						/// <summary>
						/// Also builds the tree, if necessary.
						/// </summary>
						/// <param name="searchBounds"></param>
						/// <param name="visitor"></param>
						virtual void Query(Object ^searchBounds, IItemVisitor ^visitor);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="searchBounds"></param>
						/// <param name="node"></param>
						/// <param name="matches"></param>
					private:
						void Query(Object ^searchBounds, AbstractNode ^node, IList ^matches);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="searchBounds"></param>
						/// <param name="node"></param>
						/// <param name="visitor"></param>
						void Query(Object ^searchBounds, AbstractNode ^node, IItemVisitor ^visitor);

						/// <returns>
						/// A test for intersection between two bounds, necessary because subclasses
						/// of AbstractSTRtree have different implementations of bounds.
						/// </returns>
					protected:
						virtual property IIntersectsOp ^IntersectsOp{IIntersectsOp ^get() abstract;}

						/// <summary>
						/// Also builds the tree, if necessary.
						/// </summary>
						/// <param name="searchBounds"></param>
						/// <param name="item"></param>
						virtual bool Remove(Object ^searchBounds, Object ^item);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="node"></param>
						/// <param name="item"></param>
						/// <returns></returns>
					private:
						bool RemoveItem(AbstractNode ^node, Object ^item);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="searchBounds"></param>
						/// <param name="node"></param>
						/// <param name="item"></param>
						/// <returns></returns>
						bool Remove(Object ^searchBounds, AbstractNode ^node, Object ^item);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="level"></param>
						/// <returns></returns>
					protected:
						virtual IList ^BoundablesAtLevel(int level);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="level">-1 to get items.</param>
						/// <param name="top"></param>
						/// <param name="boundables"></param>      
					private:
						void BoundablesAtLevel(int level, AbstractNode ^top, IList ^%boundables);

						/// <summary>
						/// 
						/// </summary>
						/// <returns></returns>
					protected:
						virtual IComparer ^GetComparer() abstract;
					};
				}
			}
		}
	}
}
