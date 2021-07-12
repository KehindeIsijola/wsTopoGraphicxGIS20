#include "MCIndexPointSnapper.h"
#include "../SegmentString.h"
#include "HotPixel.h"
#include "SimpleSnapRounder.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Geometries;
using namespace MapWindow::Analysis::Topology::Index;
using namespace MapWindow::Analysis::Topology::Index::Chain;
using namespace MapWindow::Analysis::Topology::Index::Strtree;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Noding
			{
				namespace Snapround
				{

					MCIndexPointSnapper::MCIndexPointSnapper(IList ^monoChains, ISpatialIndex ^index)
					{
						this->monoChains = monoChains;
						this->index = safe_cast<STRtree^>(index);
					}

					MCIndexPointSnapper::QueryVisitor::QueryVisitor(Envelope ^env, HotPixelSnapAction ^action)
					{
						this->env = env;
						this->action = action;
					}

					void MCIndexPointSnapper::QueryVisitor::VisitItem(Object ^item)
					{
						MonotoneChain ^testChain = safe_cast<MonotoneChain^>(item);
						testChain->Select(env, action);
					}

					bool MCIndexPointSnapper::Snap(HotPixel ^hotPixel, SegmentString ^parentEdge, int vertexIndex)
					{
						Envelope ^pixelEnv = hotPixel->GetSafeEnvelope();
						HotPixelSnapAction ^hotPixelSnapAction = gcnew HotPixelSnapAction(hotPixel, parentEdge, vertexIndex);
						index->Query(pixelEnv, gcnew QueryVisitor(pixelEnv, hotPixelSnapAction));
						return hotPixelSnapAction->IsNodeAdded;
					}

					bool MCIndexPointSnapper::Snap(HotPixel ^hotPixel)
					{
						return Snap(hotPixel, nullptr, -1);
					}

					MCIndexPointSnapper::HotPixelSnapAction::HotPixelSnapAction(HotPixel ^hotPixel, SegmentString ^parentEdge, int vertexIndex)
					{
						this->hotPixel = hotPixel;
						this->parentEdge = parentEdge;
						this->vertexIndex = vertexIndex;
					}

					bool MCIndexPointSnapper::HotPixelSnapAction::IsNodeAdded::get()
					{
						return isNodeAdded;
					}

					void MCIndexPointSnapper::HotPixelSnapAction::Select(MonotoneChain ^mc, int startIndex)
					{
						SegmentString ^ss = safe_cast<SegmentString^>(mc->Context);
						// don't snap a vertex to itself
						if (parentEdge != nullptr)
						{
							if (ss == parentEdge && startIndex == vertexIndex)
							{
								return;
							}
						}
						isNodeAdded = SimpleSnapRounder::AddSnappedNode(hotPixel, ss, startIndex);
					}
				}
			}
		}
	}
}
