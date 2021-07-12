#pragma once
#include "Node.h"
#include "../IItemVisitor.h"
#include "/TopoGraphicxGIS20/PrintLayoutControl/Geometries/Envelope.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Analysis { namespace Topology { namespace Index { namespace Quadtree { ref class Node; } } } } }
namespace TopoGraphicxGIS { namespace Analysis { namespace Topology { namespace Index { ref class IItemVisitor; } } } }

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
					/// The base class for nodes in a <c>Quadtree</c>.
					/// </summary>
					public ref class NodeBase abstract
					{
						#pragma region Private Variables

					private:
						Collections::IList ^_items = gcnew ArrayList();

						/// <summary>
						/// subquads are numbered as follows:
						/// 2 | 3
						/// --+--
						/// 0 | 1
						/// </summary>
						array<Node^> ^_subnode = gcnew array<Node^>(4);

						#pragma endregion

						#pragma region Constructors

						/// <summary>
						/// Creates a new instance of a NodeBase.  This is an abstract class, so this is only available through its sub-classes.
						/// </summary>
					protected:
						NodeBase();


						#pragma endregion

						#pragma region Methods

						/// <summary>
						/// Adds a new item to this node.
						/// </summary>
						/// <param name="item">The item to add to this node</param>
					public:
						virtual void Add(Object ^item);

						/// <summary>
						/// Insert items in <c>this</c> into the parameter!
						/// </summary>
						/// <param name="resultItems">IList for adding items.</param>
						/// <returns>Parameter IList with <c>this</c> items.</returns>
						virtual Collections::IList ^AddAllItems(Collections::IList ^%resultItems);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="searchEnv"></param>
						/// <param name="resultItems"></param>
						virtual void AddAllItemsFromOverlapping(Envelope ^searchEnv, Collections::IList ^%resultItems);



						/// <summary> 
						/// Removes a single item from this subtree.
						/// </summary>
						/// <param name="itemEnv">The envelope containing the item.</param>
						/// <param name="item">The item to remove.</param>
						/// <returns><c>true</c> if the item was found and removed.</returns>
						virtual bool Remove(Envelope ^itemEnv, Object ^item);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="searchEnv"></param>
						/// <param name="visitor"></param>
						virtual void Visit(Envelope ^searchEnv, IItemVisitor ^visitor);

						#pragma endregion

						#pragma region Properties 

						/// <summary>
						/// Because more than one item can be stored in each node, this returns the total count of 
						/// items contained by this node and its child nodes.
						/// </summary>
						property int Count
						{
							virtual int get();
						}

						/// <summary>
						/// Gets an integer representing how deem the deepest child of this node extends.
						/// </summary>
						property int Depth
						{
							virtual int get();
						}


						/// <summary>
						/// Gets or sets the array of 4 nodes represnting the spatial quadrants being used as children
						/// 2 | 3
						/// --+--
						/// 0 | 1
						/// </summary>
						property array<Node^> ^Nodes
						{
							array<Node^> ^get();
							void set(array<Node^> ^value);
						}


						/// <summary>
						/// Gets a boolean indicating whehter or not this node links to any nodes below it in the tree
						/// </summary>
						property bool HasChildren
						{
							virtual bool get();
						}

						/// <summary>
						/// Each node can store multiple items.  This tests whether or not there are items in this node.
						/// </summary>
						property bool HasItems
						{
							virtual bool get();
						}



						/// <summary>
						/// If this node has no childern or items, then it can be pruned
						/// </summary>
						property bool IsPrunable
						{
							virtual bool get();
						}


						/// <summary>
						/// If this node has an item, or if any of the children of this node has an item, then this is false.  
						/// </summary>
						property bool IsEmpty
						{
							virtual bool get();
						}


						/// <summary>
						/// Gets or sets the list of items that are stored in this node
						/// </summary>
						property Collections::IList ^Items
						{
							virtual Collections::IList ^get();
							virtual void set(Collections::IList ^value);
						}


						/// <summary>
						/// Gets an integer representing this node and the count of all of the children in its subnodes
						/// </summary>
						property int NodeCount
						{
							virtual int get();
						}



						#pragma endregion

						#pragma region Protected Methods

						/// <summary>
						/// 
						/// </summary>
						/// <param name="searchEnv"></param>
						/// <returns></returns>
					protected:
						virtual bool IsSearchMatch(Envelope ^searchEnv) abstract;


						#pragma endregion

						#pragma region Private Functions

						/// <summary>
						/// 
						/// </summary>
						/// <param name="searchEnv"></param>
						/// <param name="visitor"></param>
					private:
						void VisitItems(Envelope ^searchEnv, IItemVisitor ^visitor);

						#pragma endregion

						#pragma region Static

						/// <summary> 
						/// Returns the index of the subquad that wholly contains the given envelope.
						/// If none does, returns -1.
						/// </summary>
						/// <param name="env"></param>
						/// <param name="centre"></param>
					public:
						static int GetSubnodeIndex(Envelope ^env, Coordinate ^centre);

						#pragma endregion
					};
				}
			}
		}
	}
}
