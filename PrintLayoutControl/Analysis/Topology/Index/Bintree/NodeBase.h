#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Index { namespace Bintree { ref class Node; } } } } }
namespace MapWindow { namespace Analysis { namespace Topology { namespace Index { namespace Bintree { ref class Interval; } } } } }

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
					/// The base class for nodes in a <c>Bintree</c>.
					/// </summary>
					public ref class NodeBase abstract
					{
						#pragma region Private Variables

						/// <summary>
						/// Subnodes are numbered as follows:
						/// 0 | 1       
						/// </summary>
					private:
						array<Node^> ^_subnode = gcnew array<Node^>(2);
						IList ^_items = gcnew ArrayList();




						#pragma endregion

						#pragma region Constructors

						/// <summary>
						/// Since this is an abstract class, this constructor should only be called by derivative classes
						/// </summary>
					protected:
						NodeBase();



						#pragma endregion

						#pragma region Methods

						/// <summary>
						/// Adds the specified object to the items list for this node.  This will not affect child nodes.
						/// </summary>
						/// <param name="item">The object item to add to the list.</param>
					public:
						virtual void Add(Object ^item);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="items"></param>
						/// <returns></returns>
						virtual IList ^AddAllItems(IList ^items);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="interval"></param>
						/// <param name="resultItems"></param>
						/// <returns></returns>
						virtual IList ^AddAllItemsFromOverlapping(Interval ^interval, IList ^resultItems);

						#pragma endregion

						#pragma region Properties


						/// <summary>
						/// Gets the count of all the items in this node, plus all the items in all of the child nodes
						/// </summary>
						property int Count
						{
							virtual int get();
						}


						/// <summary>
						/// Gets an integer representing the maximum levels needed to be decended to account for all the child nodes
						/// </summary>
						property int Depth
						{
							virtual int get();
						}

						/// <summary>
						/// Gets a list of all the items currently stored in this node.  This does not include
						/// any items from child nodes.
						/// </summary>
						property IList ^Items
						{
							virtual IList ^get();
						}


						/// <summary>
						/// Gets the count of this node plus all of the child nodes
						/// </summary>
						property int NodeCount
						{
							virtual int get();
						}

						/// <summary>
						/// Gets the array of all the sub-nodes below this node.
						/// </summary>
						property array<Node^> ^Nodes
						{
							virtual array<Node^> ^get();
						protected:
							virtual void set(array<Node^> ^value);
						}

						#pragma endregion

						#pragma region Protected Methods

						/// <summary>
						/// 
						/// </summary>
						/// <param name="interval"></param>
						/// <returns></returns>
					protected:
						virtual bool IsSearchMatch(Interval ^interval) abstract;

						#pragma endregion

						#pragma region Static

						/// <summary> 
						/// Returns the index of the subnode that wholely contains the given interval.
						/// If none does, returns -1.
						/// </summary>
						/// <param name="interval"></param>
						/// <param name="centre"></param>
					public:
						static int GetSubnodeIndex(Interval ^interval, double centre);


						#pragma endregion
					};
				}
			}
		}
	}
}
