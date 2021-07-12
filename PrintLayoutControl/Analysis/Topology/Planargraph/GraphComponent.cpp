#include "GraphComponent.h"

using namespace System;
using namespace System::Collections;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Planargraph
			{

				void GraphComponent::SetVisited(IEnumerator ^i, bool visited)
				{
					while (i->MoveNext())
					{
						GraphComponent ^comp = safe_cast<GraphComponent^>(i->Current);
						comp->IsVisited = visited;
					}
				}

				void GraphComponent::SetMarked(IEnumerator ^i, bool marked)
				{
					while (i->MoveNext())
					{
						GraphComponent ^comp = safe_cast<GraphComponent^>(i->Current);
						comp->IsMarked = marked;
					}
				}

				GraphComponent ^GraphComponent::GetComponentWithVisitedState(IEnumerator ^i, bool visitedState)
				{
					while (i->MoveNext())
					{
						GraphComponent ^comp = safe_cast<GraphComponent^>(i->Current);
						if (comp->IsVisited == visitedState)
						{
							return comp;
						}
					}
					return nullptr;
				}

				GraphComponent::GraphComponent()
				{
				}

				bool GraphComponent::IsVisited::get()
				{
					return _isVisited;
				}

				void GraphComponent::IsVisited::set(bool value)
				{
					_isVisited = true;
				}

				bool GraphComponent::IsMarked::get()
				{
					return _isMarked;
				}

				void GraphComponent::IsMarked::set(bool value)
				{
					_isMarked = true;
				}
			}
		}
	}
}
