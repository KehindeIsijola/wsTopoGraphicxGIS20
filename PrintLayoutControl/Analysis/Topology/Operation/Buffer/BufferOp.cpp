#include "BufferOp.h"
#include "BufferBuilder.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::Geometries;
using namespace MapWindow::Analysis::Topology::Precision;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Buffer
				{

					double BufferOp::PrecisionScaleFactor(IGeometry ^g, double distance, int maxPrecisionDigits)
					{
						IEnvelope ^env = g->EnvelopeInternal;
						double envSize = Math::Max(env->Height, env->Width);
						double expandByDistance = distance > 0.0 ? distance : 0.0;
						double bufEnvSize = envSize + 2 * expandByDistance;

						// the smallest power of 10 greater than the buffer envelope
						int bufEnvLog10 = safe_cast<int>(Math::Log(bufEnvSize) / Math::Log(10) + 1.0);
						int minUnitLog10 = bufEnvLog10 - maxPrecisionDigits;

						// scale factor is inverse of min Unit size, so flip sign of exponent
						double scaleFactor = Math::Pow(10.0, -minUnitLog10);
						return scaleFactor;
					}

					IGeometry ^BufferOp::Buffer(IGeometry ^g, double distance)
					{
						BufferOp ^gBuf = gcnew BufferOp(g);
						IGeometry ^geomBuf = gBuf->GetResultGeometry(distance);
						return geomBuf;
					}

					IGeometry ^BufferOp::Buffer(Geometry ^g, double distance, BufferStyles ^endCapStyle)
					{
						BufferOp ^gBuf = gcnew BufferOp(g);
						gBuf->EndCapStyle = endCapStyle;
						IGeometry ^geomBuf = gBuf->GetResultGeometry(distance);
						return geomBuf;
					}

					IGeometry ^BufferOp::Buffer(Geometry ^g, double distance, int quadrantSegments)
					{
						BufferOp ^bufOp = gcnew BufferOp(g);
						bufOp->QuadrantSegments = quadrantSegments;
						IGeometry ^geomBuf = bufOp->GetResultGeometry(distance);
						return geomBuf;
					}

					IGeometry ^BufferOp::Buffer(IGeometry ^g, double distance, int quadrantSegments, BufferStyles ^endCapStyle)
					{
						BufferOp ^bufOp = gcnew BufferOp(g);
						bufOp->EndCapStyle = endCapStyle;
						bufOp->QuadrantSegments = quadrantSegments;
						IGeometry ^geomBuf = bufOp->GetResultGeometry(distance);
						return geomBuf;
					}

					BufferOp::BufferOp(IGeometry ^g)
					{
						argGeom = g;
					}

					BufferStyles ^BufferOp::EndCapStyle::get()
					{
						return endCapStyle;
					}

					void BufferOp::EndCapStyle::set(BufferStyles ^value)
					{
						endCapStyle = value;
					}

					int BufferOp::QuadrantSegments::get()
					{
						return quadrantSegments;
					}

					void BufferOp::QuadrantSegments::set(int value)
					{
						quadrantSegments = value;
					}

					IGeometry ^BufferOp::GetResultGeometry(double distance)
					{
						this->distance = distance;
						ComputeGeometry();
						return resultGeometry;
					}

					IGeometry ^BufferOp::GetResultGeometry(double distance, int quadrantSegments)
					{
						this->distance = distance;
						QuadrantSegments = quadrantSegments;
						ComputeGeometry();
						return resultGeometry;
					}

					void BufferOp::ComputeGeometry()
					{
						BufferOriginalPrecision();
						if (resultGeometry != nullptr)
						{
							return;
						}

						// try and compute with decreasing precision
						for (int precDigits = MaxPrecisionDigits; precDigits >= 0; precDigits--)
						{
							try
							{
								BufferFixedPrecision(precDigits);
							}
							catch (TopologyException ^ex)
							{
								saveException = ex;
								// don't propagate the exception - it will be detected by fact that resultGeometry is null
							}
							if (resultGeometry != nullptr)
							{
								return;
							}
						}

						// tried everything - have to bail
						throw saveException;
					}

					void BufferOp::BufferOriginalPrecision()
					{
						try
						{
							BufferBuilder ^bufBuilder = gcnew BufferBuilder();
							bufBuilder->QuadrantSegments = quadrantSegments;
							bufBuilder->EndCapStyle = endCapStyle;
							resultGeometry = bufBuilder->Buffer(argGeom, distance);
						}
						catch (TopologyException ^ex)
						{
							saveException = ex;
							// don't propagate the exception - it will be detected by fact that resultGeometry is null
						}
					}

					void BufferOp::BufferFixedPrecision(int precisionDigits)
					{
						double sizeBasedScaleFactor = PrecisionScaleFactor(argGeom, distance, precisionDigits);

						PrecisionModel ^fixedPM = gcnew PrecisionModel(sizeBasedScaleFactor);

						// don't change the precision model of the Geometry, just reduce the precision
						SimpleGeometryPrecisionReducer ^reducer = gcnew SimpleGeometryPrecisionReducer(fixedPM);
						IGeometry ^reducedGeom = reducer->Reduce(argGeom);

						BufferBuilder ^bufBuilder = gcnew BufferBuilder();
						bufBuilder->WorkingPrecisionModel = fixedPM;
						bufBuilder->QuadrantSegments = quadrantSegments;

						// this may throw an exception, if robustness errors are encountered
						resultGeometry = bufBuilder->Buffer(reducedGeom, distance);
					}
				}
			}
		}
	}
}
