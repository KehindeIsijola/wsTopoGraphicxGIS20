#pragma once

#include "QuadNodeCollection.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Collections;
using namespace System::Text;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Main
	{
		namespace Generic
		{
			/// <summary>
			/// One rectangle in the entire collection
			/// </summary>
			generic<typename T>
			public ref class QuadNode
			{
				#pragma region Private Fields

			private:
				int _Level = 0;
				IEnvelope ^_envelope;
				QuadNodeCollection<T> ^_Nodes;
				List<T> ^_Items;
				#pragma endregion

				#pragma region Constructor

				/// <summary>
				/// Creates a new instance of a single rectangular region in a quad-tree
				/// </summary>
				/// <param name="envelope">The envelope for this quadrant</param>
				/// <param name="level">The depth in the tree for this node</param>
			public:
				QuadNode(IEnvelope ^envelope, int level)
				{
					_Level = level;
					_envelope = envelope;
					_Nodes = gcnew QuadNodeCollection<T>(envelope, level);

				}

				/// <summary>
				/// At the final depth
				/// </summary>
				/// <param name="envelope">The envelope for this quadrant</param>
				QuadNode(IEnvelope ^envelope)
				{
					_Level = 0;
					_envelope = envelope;
					_Items = gcnew List<T>();
				}

				#pragma endregion

				#pragma region Properties

				/// <summary>
				/// Gets the envelope for this node
				/// </summary>
				property IEnvelope ^Envelope
				{
					IEnvelope ^get()
					{
						return _envelope;
					}
				}

				/// <summary>
				/// Gets the maximum level for this quad tree
				/// </summary>
				property int Level
				{
					int get()
					{
						return _Level;
					}
				}

				/// <summary>
				/// Checks the specified envelope and returns all the objects that "might" be contained
				/// within the Envelope based on the specified quad-tree depth.
				/// </summary>
				/// <param name="testEnvelope">The rectangular region to investigate</param>
				/// <returns>A list of objects.</returns>
				List<T> ^Query(IEnvelope ^testEnvelope)
				{
					List<T> ^temp = gcnew List<T>();
					if (testEnvelope->Intersects(_envelope))
					{
						if (_Level == 0)
						{
							return _Items;
						}
						for each (QuadNode<T> ^node in _Nodes)
						{
							List<T> ^nodequery = node->Query(testEnvelope);
							if (nodequery != nullptr)
							{
								temp->AddRange(nodequery);
							}
						}
						return temp;
					}
					return nullptr;
				}

				/// <summary>
				/// Obtains the list of child nodes belonging to this node
				/// </summary>
				property QuadNodeCollection<T> ^Nodes
				{
					QuadNodeCollection<T> ^get()
					{
						return _Nodes;
					}
				}

				/// <summary>
				/// Gets or sets the arraylist of items contained in this quad.
				/// If this is the 0th level, it simply returns its own list.
				/// If this level is higher than 0, it will sequentially 
				/// </summary>
				property List<T> ^Items
				{
					List<T> ^get()
					{
						if (_Level == 0)
						{
							return _Items;
						}
						else
						{
							List<T> ^list = gcnew List<T>();
							for each (QuadNode<T> ^node in _Nodes)
							{
								list->AddRange(node->Items);
							}
							return list;
						}

					}
				}

				/// <summary>
				/// Adds the item to the tree based on the coordinates.  This will return false
				/// if the specified coordinates fell outside the envelope.
				/// </summary>
				/// <param name="X">The X coordinate</param>
				/// <param name="Y">The Y coordinate</param>
				/// <param name="Item">The item to add</param>
				bool Add(double X, double Y, T Item)
				{
					if (_Level == 0)
					{
						_Items->Add(Item);
						return true;
					}
					else
					{
						QuadNode<T> ^node = _Nodes->GetFromPoint(X, Y);
						if (node == nullptr)
						{
							return false;
						}
						return _Nodes->GetFromPoint(X, Y)->Add(X, Y, Item);
					}
				}
				#pragma endregion
			};
		}
	}
}
