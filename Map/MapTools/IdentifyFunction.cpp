using namespace System;

#include "IdentifyFunction.h"
#include "../Components/IMap.h"
#include "GeoMouseArgs.h"
#include "../Drawing/IMapLayer.h"
#include "../Drawing/Vectors/IMapFeatureLayer.h"

using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Forms;
namespace TopoGraphicxGIS
{
	namespace Map
	{

		IdentifyFunction::IdentifyFunction(IMap ^inMap) : MapFunction(inMap)
		{

		}

		void IdentifyFunction::OnMouseUp(GeoMouseArgs ^e)
		{
			Coordinate ^c1 = e->Map->PixelToProj(gcnew System::Drawing::Point(e->X - 8, e->Y - 8));
			Coordinate ^c2 = e->Map->PixelToProj(gcnew System::Drawing::Point(e->X + 8, e->Y + 8));
			Coordinate ^center = e->Map->PixelToProj(gcnew System::Drawing::Point(e->X, e->Y));
			IEnvelope ^tolerant = gcnew Envelope(c1, c2);
			IEnvelope ^strict = gcnew Envelope(center, center);

			if (frmFeatureIdentifier == nullptr)
			{
				frmFeatureIdentifier = gcnew FeatureIdentifier();
			}
			frmFeatureIdentifier->SuspendLayout();
			frmFeatureIdentifier->Clear();
			Identify(e->Map->Layers, strict, tolerant);
			frmFeatureIdentifier->ReSelect();
			frmFeatureIdentifier->ResumeLayout();
			frmFeatureIdentifier->Show();
			MapFunction::OnMouseUp(e);
		}

		void IdentifyFunction::Identify(IEnumerable<ILayer^> ^layers, IEnvelope ^strict, IEnvelope ^tolerant)
		{
			for each (IMapLayer ^layer in layers)
			{
				IGroup ^grp = dynamic_cast<IGroup^>(layer);
				if (grp != nullptr)
				{
					Identify(grp->Layers, strict, tolerant);
				}
				else
				{
					IMapFeatureLayer ^gfl = dynamic_cast<IMapFeatureLayer^>(layer);
					if (gfl != nullptr)
					{
						if (gfl->DataSet->FeatureType == FeatureTypes::Polygon)
						{
							frmFeatureIdentifier->Add(gfl, strict);
						}
						else
						{
							frmFeatureIdentifier->Add(gfl, tolerant);
						}
					}
				}

			}
		}
	}
}
