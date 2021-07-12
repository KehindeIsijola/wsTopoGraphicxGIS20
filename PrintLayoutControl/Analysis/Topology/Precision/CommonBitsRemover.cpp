#include "CommonBitsRemover.h"
#include "CommonBits.h"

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

				CommonBitsRemover::CommonBitsRemover()
				{
				}

				void CommonBitsRemover::Add(IGeometry ^geom)
				{
					geom->Apply(ccFilter);
					commonCoord = ccFilter->CommonCoordinate;
				}

				Coordinate ^CommonBitsRemover::CommonCoordinate::get()
				{
					return commonCoord;
				}

				Geometry ^CommonBitsRemover::RemoveCommonBits(Geometry ^geom)
				{
					if (commonCoord->X == 0.0 && commonCoord->Y == 0.0)
					{
						return geom;
					}
					Coordinate ^invCoord = gcnew Coordinate(commonCoord);
					invCoord->X = -invCoord->X;
					invCoord->Y = -invCoord->Y;
					Translater ^trans = gcnew Translater(invCoord);
					geom->Apply(trans);
					geom->GeometryChanged();
					return geom;
				}

				void CommonBitsRemover::AddCommonBits(IGeometry ^geom)
				{
					Translater ^trans = gcnew Translater(commonCoord);
					geom->Apply(trans);
					geom->GeometryChanged();
				}

				void CommonBitsRemover::CommonCoordinateFilter::Filter(Coordinate ^coord)
				{
					commonBitsX->Add(coord->X);
					commonBitsY->Add(coord->Y);
				}

				Coordinate ^CommonBitsRemover::CommonCoordinateFilter::CommonCoordinate::get()
				{
					return gcnew Coordinate(commonBitsX->Common, commonBitsY->Common);
				}

				CommonBitsRemover::Translater::Translater(Coordinate ^trans)
				{
					this->trans = trans;
				}

				void CommonBitsRemover::Translater::Filter(Coordinate ^coord)
				{
					coord->X += trans->X;
					coord->Y += trans->Y;
				}
			}
		}
	}
}
