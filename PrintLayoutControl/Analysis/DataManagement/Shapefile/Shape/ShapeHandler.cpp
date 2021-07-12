#include "ShapeHandler.h"
#include "../../BigEndianBinaryReader.h"

using namespace System;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace DataManagement
		{
			namespace Shapefile
			{
				namespace Shape
				{

					ShapeHandler::ShapeHandler()
					{
					}

					IEnvelope ^ShapeHandler::GetEnvelopeExternal(PrecisionModel ^precisionModel, IEnvelope ^envelope)
					{
						// get envelose in external coordinates
						Coordinate ^min = gcnew Coordinate(envelope->Minimum.X, envelope->Minimum.Y);
						Coordinate ^max = gcnew Coordinate(envelope->Maximum.X, envelope->Maximum.Y);
						// min = precisionModel.ToExternal(min);            
						// max = precisionModel.ToExternal(max);            
						Envelope ^bounds = gcnew Envelope(min->X, max->X, min->Y, max->Y);
						return bounds;
					}
				}
			}
		}
	}
}
