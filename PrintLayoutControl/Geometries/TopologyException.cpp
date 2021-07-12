#include "TopologyException.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		String ^TopologyException::MsgWithCoord(String ^msg, Coordinate ^pt)
		{
			if (pt != nullptr)
			{
			return msg + " [ " + pt + " ]";
			}
			return msg;
		}

		TopologyException::TopologyException(String ^msg) : ApplicationException(msg)
		{
		}

		TopologyException::TopologyException(String ^msg, Coordinate ^pt) : ApplicationException(MsgWithCoord(msg, pt))
		{
			this->pt = gcnew Coordinate(pt);
		}

		Coordinate ^TopologyException::Coordinate::get()
		{
			return pt;
		}
	}
}
