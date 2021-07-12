#include "EnhancedPrecisionOp.h"
#include "CommonBitsOp.h"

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

				EnhancedPrecisionOp::EnhancedPrecisionOp()
				{
				}

				IGeometry ^EnhancedPrecisionOp::Intersection(IGeometry ^geom0, IGeometry ^geom1)
				{
					ApplicationException ^originalEx = nullptr;
					try
					{
						IGeometry ^result = geom0->Intersection(geom1);
						return result;
					}
					catch (ApplicationException ^ex)
					{
						originalEx = ex;
					}
					/*
					 * If we are here, the original op encountered a precision problem
					 * (or some other problem).  Retry the operation with
					 * enhanced precision to see if it succeeds
					 */
					try
					{
						CommonBitsOp ^cbo = gcnew CommonBitsOp(true);
						IGeometry ^resultEP = cbo->Intersection(geom0, geom1);
						// check that result is a valid point after the reshift to orginal precision
						if (!resultEP->IsValid)
						{
							throw originalEx;
						}
						return resultEP;
					}
					catch (ApplicationException ^e1)
					{
						throw originalEx;
					}
				}

				IGeometry ^EnhancedPrecisionOp::Union(IGeometry ^geom0, IGeometry ^geom1)
				{
					ApplicationException ^originalEx = nullptr;
					try
					{
						IGeometry ^result = geom0->Union(geom1);
						return result;
					}
					catch (ApplicationException ^ex)
					{
						originalEx = ex;
					}
					/*
					 * If we are here, the original op encountered a precision problem
					 * (or some other problem).  Retry the operation with
					 * enhanced precision to see if it succeeds
					 */
					try
					{
						CommonBitsOp ^cbo = gcnew CommonBitsOp(true);
						IGeometry ^resultEP = cbo->Union(geom0, geom1);
						// check that result is a valid point after the reshift to orginal precision
						if (!resultEP->IsValid)
						{
							throw originalEx;
						}
						return resultEP;
					}
					catch (ApplicationException ^e1)
					{
						throw originalEx;
					}
				}

				IGeometry ^EnhancedPrecisionOp::Difference(IGeometry ^geom0, IGeometry ^geom1)
				{
					ApplicationException ^originalEx = nullptr;
					try
					{
						IGeometry ^result = geom0->Difference(geom1);
						return result;
					}
					catch (ApplicationException ^ex)
					{
						originalEx = ex;
					}
					/*
					 * If we are here, the original op encountered a precision problem
					 * (or some other problem).  Retry the operation with
					 * enhanced precision to see if it succeeds
					 */
					try
					{
						CommonBitsOp ^cbo = gcnew CommonBitsOp(true);
						IGeometry ^resultEP = cbo->Difference(geom0, geom1);
						// check that result is a valid point after the reshift to orginal precision
						if (!resultEP->IsValid)
						{
							throw originalEx;
						}
						return resultEP;
					}
					catch (ApplicationException ^e1)
					{
						throw originalEx;
					}
				}

				IGeometry ^EnhancedPrecisionOp::SymDifference(IGeometry ^geom0, IGeometry ^geom1)
				{
					ApplicationException ^originalEx = nullptr;
					try
					{
						IGeometry ^result = geom0->SymmetricDifference(geom1);
						return result;
					}
					catch (ApplicationException ^ex)
					{
						originalEx = ex;
					}
					/*
					 * If we are here, the original op encountered a precision problem
					 * (or some other problem).  Retry the operation with
					 * enhanced precision to see if it succeeds
					 */
					try
					{
						CommonBitsOp ^cbo = gcnew CommonBitsOp(true);
						IGeometry ^resultEP = cbo->SymDifference(geom0, geom1);
						// check that result is a valid point after the reshift to orginal precision
						if (!resultEP->IsValid)
						{
							throw originalEx;
						}
						return resultEP;
					}
					catch (ApplicationException ^e1)
					{
						throw originalEx;
					}
				}

				IGeometry ^EnhancedPrecisionOp::Buffer(Geometry ^geom, double distance)
				{
					ApplicationException ^originalEx = nullptr;
					try
					{
						Geometry ^result = safe_cast<Geometry^>(geom->Buffer(distance));
						return result;
					}
					catch (ApplicationException ^ex)
					{
						originalEx = ex;
					}
					/*
					 * If we are here, the original op encountered a precision problem
					 * (or some other problem).  Retry the operation with
					 * enhanced precision to see if it succeeds
					 */
					try
					{
						CommonBitsOp ^cbo = gcnew CommonBitsOp(true);
						IGeometry ^resultEP = cbo->Buffer(geom, distance);
						// check that result is a valid point after the reshift to orginal precision
						if (!resultEP->IsValid)
						{
							throw originalEx;
						}
						return resultEP;
					}
					catch (ApplicationException ^e1)
					{
						throw originalEx;
					}
				}
			}
		}
	}
}
