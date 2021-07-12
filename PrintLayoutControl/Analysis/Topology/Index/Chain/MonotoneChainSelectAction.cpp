#include "MonotoneChainSelectAction.h"
#include "MonotoneChain.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Index
			{
				namespace Chain
				{

					void MonotoneChainSelectAction::Select(MonotoneChain ^mc, int start)
					{
						mc->GetLineSegment(start, SelectedSegment);
						Select(SelectedSegment);
					}

					void MonotoneChainSelectAction::Select(LineSegment ^seg)
					{
					}
				}
			}
		}
	}
}
