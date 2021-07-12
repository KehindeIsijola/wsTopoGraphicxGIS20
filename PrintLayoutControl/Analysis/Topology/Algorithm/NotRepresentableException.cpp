#include "NotRepresentableException.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Algorithm
			{

				NotRepresentableException::NotRepresentableException() : ApplicationException("Projective point not representable on the Cartesian plane.")
				{
				}
			}
		}
	}
}
