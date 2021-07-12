using namespace System;

#include "TransformManager.h"
#include "ITransform.h"
#include "Aitoff.h"
#include "AlbersEqualArea.h"
#include "AzimuthalEquidistant.h"
#include "BipolarObliqueConformalConic.h"
#include "Bonne.h"
#include "Cassini.h"
#include "CylindricalEqualArea.h"
#include "CrasterParabolic.h"
#include "Eckert1.h"
#include "Eckert2.h"
#include "Eckert3.h"
#include "Eckert4.h"
#include "Eckert5.h"
#include "Eckert6.h"
#include "EquidistantCylindrical.h"
#include "EquidistantConic.h"
#include "Foucaut.h"
#include "GallStereographic.h"
#include "GeneralSinusoidal.h"
#include "GeostationarySatellite.h"
#include "Gnomonic.h"
#include "GoodeHomolosine.h"
#include "Kavraisky5.h"
#include "Kavraisky7.h"
#include "Krovak.h"
#include "LambertAzimuthalEqualArea.h"
#include "LambertConformalConic.h"
#include "LambertEqualAreaConic.h"
#include "LongLat.h"
#include "Loximuthal.h"
#include "McBrydeThomasFlatPolarSine.h"
#include "Mercator.h"
#include "MillerCylindrical.h"
#include "Mollweide.h"
#include "NewZealandMapGrid.h"
#include "ObliqueStereographicAlternative.h"
#include "ObliqueCylindricalEqualArea.h"
#include "ObliqueMercator.h"
#include "Orthographic.h"
#include "Polyconic.h"
#include "PutinsP1.h"
#include "QuarticAuthalic.h"
#include "Robinson.h"
#include "Sinusoidal.h"
#include "Stereographic.h"
#include "SwissObliqueMercator.h"
#include "TransverseMercator.h"
#include "TwoPointEquidistant.h"
#include "UniversalPolarStereographic.h"
#include "UniversalTransverseMercator.h"
#include "VanderGrinten1.h"
#include "Wagner4.h"
#include "Wagner5.h"
#include "Wagner6.h"
#include "Winkel1.h"
#include "Winkel2.h"
#include "WinkelTripel.h"
#include "../ProjectionException.h"

using namespace System::Collections::Generic;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		TransformManager::TransformManager()
		{
			_transforms = gcnew List<ITransform^>();
			_transforms->Add(gcnew Aitoff());
			_transforms->Add(gcnew AlbersEqualArea());
			_transforms->Add(gcnew AzimuthalEquidistant());
			_transforms->Add(gcnew BipolarObliqueConformalConic());
			_transforms->Add(gcnew Bonne());
			_transforms->Add(gcnew Cassini());
			_transforms->Add(gcnew CylindricalEqualArea());
			_transforms->Add(gcnew CrasterParabolic());
			_transforms->Add(gcnew Eckert1());
			_transforms->Add(gcnew Eckert2());
			_transforms->Add(gcnew Eckert3());
			_transforms->Add(gcnew Eckert4());
			_transforms->Add(gcnew Eckert5());
			_transforms->Add(gcnew Eckert6());
			_transforms->Add(gcnew EquidistantCylindrical());
			_transforms->Add(gcnew EquidistantConic());
			_transforms->Add(gcnew Foucaut());
			_transforms->Add(gcnew GallStereographic());
			_transforms->Add(gcnew GeneralSinusoidal());
			_transforms->Add(gcnew GeostationarySatellite());
			_transforms->Add(gcnew Gnomonic());
			_transforms->Add(gcnew GoodeHomolosine());
			_transforms->Add(gcnew Kavraisky5());
			_transforms->Add(gcnew Kavraisky7());
			_transforms->Add(gcnew Krovak());
			_transforms->Add(gcnew LambertAzimuthalEqualArea());
			_transforms->Add(gcnew LambertConformalConic());
			_transforms->Add(gcnew LambertEqualAreaConic());
			_transforms->Add(gcnew LongLat());
			_transforms->Add(gcnew Loximuthal());
			_transforms->Add(gcnew McBrydeThomasFlatPolarSine());
			_transforms->Add(gcnew Mercator());
			_transforms->Add(gcnew MillerCylindrical());
			_transforms->Add(gcnew Mollweide());
			_transforms->Add(gcnew NewZealandMapGrid());
			_transforms->Add(gcnew ObliqueStereographicAlternative());
			_transforms->Add(gcnew ObliqueCylindricalEqualArea());
			_transforms->Add(gcnew ObliqueMercator());
			_transforms->Add(gcnew Orthographic());
			_transforms->Add(gcnew Polyconic());
			_transforms->Add(gcnew PutinsP1());
			_transforms->Add(gcnew QuarticAuthalic());
			_transforms->Add(gcnew Robinson());
			_transforms->Add(gcnew Sinusoidal());
			_transforms->Add(gcnew Stereographic());
			_transforms->Add(gcnew SwissObliqueMercator());
			_transforms->Add(gcnew TransverseMercator());
			_transforms->Add(gcnew TwoPointEquidistant());
			_transforms->Add(gcnew UniversalPolarStereographic());
			_transforms->Add(gcnew UniversalTransverseMercator());
			_transforms->Add(gcnew VanderGrinten1());
			_transforms->Add(gcnew Wagner4());
			_transforms->Add(gcnew Wagner5());
			_transforms->Add(gcnew Wagner6());
			_transforms->Add(gcnew Winkel1());
			_transforms->Add(gcnew Winkel2());
			_transforms->Add(gcnew WinkelTripel());


		}

		ITransform ^TransformManager::GetProj4(String ^name)
		{
			for each (ITransform ^transform in _transforms)
			{
				if (transform->Proj4Name == name)
				{
					return transform->Copy();
				}
				if (transform->Proj4Aliases == nullptr)
				{
					continue;
				}
				for each (String ^prj4name in transform->Proj4Aliases)
				{
					if (prj4name == name)
					{
						return transform->Copy();
					}
				}
			}
			throw gcnew ProjectionException(37);
		}

		ITransform ^TransformManager::GetProjection(String ^name)
		{
			for each (ITransform ^transform in _transforms)
			{
				array<String^> ^esriNames = transform->Name->Split(';');
				for each (String ^esriName in esriNames)
				{
					if (name == esriName)
					{
						return transform;
					}
				}

			}
			throw gcnew ProjectionException(37);
		}

		List<ITransform^> ^TransformManager::Transforms::get()
		{
			return _transforms;
		}

		TransformManager ^TransformManager::DefaultTransformManager::get()
		{
			return _defaultManager;
		}
	}
}
