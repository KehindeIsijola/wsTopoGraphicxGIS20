#include "NeighborsOutOfRangeException.h"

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
			namespace KDTree
			{

				NeighborsOutOfRangeException::NeighborsOutOfRangeException() : ArgumentOutOfRangeException(MessageStrings::ArgumentOutOfRangeException_S->Replace("%S", "numNeighbors"))
				{
				}
			}
		}
	}
}
