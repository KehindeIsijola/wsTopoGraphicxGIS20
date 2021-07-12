#include "LineStringAdder.h"
#include "Polygonizer.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace MapWindow;
using namespace MapWindow::Main;
using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Polygonize
				{

					LineStringAdder::LineStringAdder(Polygonizer ^container)
					{
					  this->container = container;
					}

					void LineStringAdder::Filter(IGeometry ^g)
					{
						ILineString ^l = dynamic_cast<ILineString^>(g);
						if (l != nullptr)
						{
							container->Add(l);
						}
					}
				}
			}
		}
	}
}
