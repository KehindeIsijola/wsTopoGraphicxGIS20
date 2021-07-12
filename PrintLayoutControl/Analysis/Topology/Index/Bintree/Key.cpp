#include "Key.h"
#include "Interval.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::Analysis::Topology::Index::Quadtree;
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

					int Key::ComputeLevel(MapWindow::Analysis::Topology::Index::Bintree::Interval ^interval)
					{
						double dx = interval->Width;
						int level = DoubleBits::GetExponent(dx) + 1;
						return level;
					}

					Key::Key(MapWindow::Analysis::Topology::Index::Bintree::Interval ^interval)
					{
						ComputeKey(interval);
					}

					double Key::Point::get()
					{
						return pt;
					}

					int Key::Level::get()
					{
						return level;
					}

					MapWindow::Analysis::Topology::Index::Bintree::Interval ^Key::Interval::get()
					{
						return interval;
					}

					void Key::ComputeKey(MapWindow::Analysis::Topology::Index::Bintree::Interval ^itemInterval)
					{
						level = ComputeLevel(itemInterval);
						interval = gcnew Interval();
						ComputeInterval(level, itemInterval);
						// MD - would be nice to have a non-iterative form of this algorithm
						while (!interval->Contains(itemInterval))
						{
							level += 1;
							ComputeInterval(level, itemInterval);
						}
					}

					void Key::ComputeInterval(int level, MapWindow::Analysis::Topology::Index::Bintree::Interval ^itemInterval)
					{
						double size = DoubleBits::PowerOf2(level);
						pt = Math::Floor(itemInterval->Min / size) * size;
						interval->Init(pt, pt + size);
					}
				}
			}
		}
	}
}
