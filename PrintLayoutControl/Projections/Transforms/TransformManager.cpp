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
			_transforms->Add(reinterpret_cast<Transform^>(gcnew Aitoff()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew AlbersEqualArea()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew AzimuthalEquidistant()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew BipolarObliqueConformalConic()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew Bonne()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew Cassini()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew CylindricalEqualArea()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew CrasterParabolic()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew Eckert1()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew Eckert2()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew Eckert3()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew Eckert4()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew Eckert5()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew Eckert6()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew EquidistantCylindrical()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew EquidistantConic()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew Foucaut()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew GallStereographic()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew GeneralSinusoidal()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew GeostationarySatellite()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew Gnomonic()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew GoodeHomolosine()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew Kavraisky5()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew Kavraisky7()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew Krovak()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew LambertAzimuthalEqualArea()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew LambertConformalConic()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew LambertEqualAreaConic()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew LongLat()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew Loximuthal()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew McBrydeThomasFlatPolarSine()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew Mercator()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew MillerCylindrical()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew Mollweide()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew NewZealandMapGrid()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew ObliqueStereographicAlternative()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew ObliqueCylindricalEqualArea()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew ObliqueMercator()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew Orthographic()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew Polyconic()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew PutinsP1()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew QuarticAuthalic()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew Robinson()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew Sinusoidal()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew Stereographic()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew SwissObliqueMercator()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew TransverseMercator()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew TwoPointEquidistant()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew UniversalPolarStereographic()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew UniversalTransverseMercator()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew VanderGrinten1()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew Wagner4()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew Wagner5()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew Wagner6()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew Winkel1()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew WinkelTripel()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew WinkelTripel()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew Winkel2()));
			_transforms->Add(reinterpret_cast<Transform^>(gcnew WinkelTripel()));


		}

		ITransform ^TransformManager::GetProj4(String ^name)
		{
			for each (ITransform ^transform in _transforms)
			{
				if (transform->Proj4Name == name)
				{
					return transform;// ->Copy();
				}
				if (transform->Proj4Aliases == nullptr)
				{
					continue;
				}
				for each (String ^prj4name in transform->Proj4Aliases)
				{
					if (prj4name == name)
					{
						return transform;// ->Copy();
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
