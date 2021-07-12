#include "RelateOp.h"
#include "RelateComputer.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::Analysis::Topology::Operation;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Relate
				{

					IntersectionMatrix ^RelateOp::Relate(IGeometry ^a, IGeometry ^b)
					{
						RelateOp ^relOp = gcnew RelateOp(a, b);
						IntersectionMatrix ^im = relOp->IntersectionMatrix;
						return im;
					}

					RelateOp::RelateOp(IGeometry ^g0, IGeometry ^g1) : GeometryGraphOperation(g0, g1)
					{
						relate = gcnew RelateComputer(arg);
					}

					IntersectionMatrix ^RelateOp::IntersectionMatrix::get()
					{
						return relate->ComputeIM();
					}
				}
			}
		}
	}
}
