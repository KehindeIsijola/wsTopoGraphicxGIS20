#include "AbstractNode.h"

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

					AbstractNode::AbstractNode(int level)
					{
						this->level = level;
					}

					IList ^AbstractNode::ChildBoundables::get()
					{
						return childBoundables;
					}

					Object ^AbstractNode::Bounds::get()
					{
						if (bounds == nullptr)
						{
							bounds = ComputeBounds();
						}
						return bounds;
					}

					int AbstractNode::Level::get()
					{
						return level;
					}

					void AbstractNode::AddChildBoundable(IBoundable ^childBoundable)
					{
						Assert::IsTrue(bounds == nullptr);
						childBoundables->Add(childBoundable);
					}
				}
			}
		}
	}
}
