#pragma once

#include "QuadNode.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Text;

namespace TopoGraphicxGIS
{
	namespace Main
	{
		namespace Generic
		{
			/// <summary>
			/// An enumerator for the PointQuadNode
			/// </summary>
			generic<typename T>
			public ref class QuadNodeEnumerator : IEnumerator<QuadNode<T>^>
			{
			private:
				int _Index = 0;
				array<QuadNode<T>^> ^_Nodes;

				/// <summary>
				/// Creates a new instance of an enumerator
				/// </summary>
				/// <param name="nodes">Nodes</param>
			public:
				QuadNodeEnumerator(array<QuadNode<T>^> ^nodes)
				{
					_Nodes = nodes;
					_Index = -1;
				}


				#pragma region IEnumerator<PointQuadNode> Members

				/// <summary>
				/// Gets the current QuadNode
				/// </summary>
				property QuadNode<T> ^Current
				{
					virtual QuadNode<T> ^get() sealed
					{
						if (_Index < 0 || _Index > 4)
						{
							throw gcnew IndexOutOfRangeException("use MoveNext() to get to the first member");
						}
						return _Nodes[_Index];
					}
				}

				#pragma endregion

				#pragma region IDisposable Members

				/// <summary>
				/// Does nothing
				/// </summary>
				~QuadNodeEnumerator()
				{
					// there are no unmanaged elements here
				}

				#pragma endregion

				#pragma region IEnumerator Members

				/// <summary>
				/// Gets the current PointQuadNode as an object
				/// </summary>
				property Object ^System_Collections_IEnumerator_Current
				{
					virtual Object ^get() sealed = System::Collections::IEnumerator::Current::get
					{
						if (_Index < 0 || _Index > 4)
						{
							throw gcnew IndexOutOfRangeException("use MoveNext() to get to the first member");
						}
						return _Nodes[_Index];
					}
				}

				/// <summary>
				/// Advances to the next member.  This should be called once to advance to the first member.
				/// </summary>
				/// <returns>Returns true if there is a node to advance to.</returns>
				virtual bool MoveNext() sealed
				{
					_Index++;
					while (_Index < 4 && _Nodes[_Index] == nullptr)
					{
						_Index++;
					}
					if (_Index > 3)
					{
						return false;
					}
					return true;
				}

				/// <summary>
				/// Resets the enumerator 
				/// </summary>
				virtual void Reset() sealed
				{
					_Index = -1;
				}



				#pragma endregion



			};
		}
	}
}
