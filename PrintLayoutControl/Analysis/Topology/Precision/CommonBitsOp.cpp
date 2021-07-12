#include "CommonBitsOp.h"
#include "CommonBitsRemover.h"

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
			namespace Precision
			{

				CommonBitsOp::CommonBitsOp() : CommonBitsOp(true)
				{
				}

				CommonBitsOp::CommonBitsOp(bool returnToOriginalPrecision)
				{
					this->returnToOriginalPrecision = returnToOriginalPrecision;
				}

				IGeometry ^CommonBitsOp::Intersection(IGeometry ^geom0, IGeometry ^geom1)
				{
					array<IGeometry^> ^geom = RemoveCommonBits(geom0, geom1);
					return ComputeResultPrecision(geom[0]->Intersection(geom[1]));
				}

				IGeometry ^CommonBitsOp::Union(IGeometry ^geom0, IGeometry ^geom1)
				{
					array<IGeometry^> ^geom = RemoveCommonBits(geom0, geom1);
					return ComputeResultPrecision(geom[0]->Union(geom[1]));
				}

				IGeometry ^CommonBitsOp::Difference(IGeometry ^geom0, IGeometry ^geom1)
				{
					array<IGeometry^> ^geom = RemoveCommonBits(geom0, geom1);
					return ComputeResultPrecision(geom[0]->Difference(geom[1]));
				}

				IGeometry ^CommonBitsOp::SymDifference(IGeometry ^geom0, IGeometry ^geom1)
				{
					array<IGeometry^> ^geom = RemoveCommonBits(geom0, geom1);
					return ComputeResultPrecision(geom[0]->SymmetricDifference(geom[1]));
				}

				IGeometry ^CommonBitsOp::Buffer(IGeometry ^geom0, double distance)
				{
					IGeometry ^geom = RemoveCommonBits(geom0);
					return ComputeResultPrecision(safe_cast<Geometry^>(geom->Buffer(distance)));
				}

				IGeometry ^CommonBitsOp::ComputeResultPrecision(IGeometry ^result)
				{
					if (returnToOriginalPrecision)
					{
						cbr->AddCommonBits(result);
					}
					return result;
				}

				IGeometry ^CommonBitsOp::RemoveCommonBits(IGeometry ^geom0)
				{
					cbr = gcnew CommonBitsRemover();
					cbr->Add(geom0);
					IGeometry ^geom = cbr->RemoveCommonBits(safe_cast<Geometry^>(geom0->Clone()));
					return geom;
				}

				array<IGeometry^> ^CommonBitsOp::RemoveCommonBits(IGeometry ^geom0, IGeometry ^geom1)
				{
					cbr = gcnew CommonBitsRemover();
					cbr->Add(geom0);
					cbr->Add(geom1);
					array<IGeometry^> ^geom = gcnew array<Geometry^>(2);
					geom[0] = cbr->RemoveCommonBits(safe_cast<Geometry^>(geom0->Clone()));
					geom[1] = cbr->RemoveCommonBits(safe_cast<Geometry^>(geom1->Clone()));
					return geom;
				}
			}
		}
	}
}
