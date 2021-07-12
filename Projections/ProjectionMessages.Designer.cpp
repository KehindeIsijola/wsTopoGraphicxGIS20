#include "ProjectionMessages.Designer.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{
		using namespace System;

		ProjectionMessages::ProjectionMessages()
		{
		}

		System::Resources::ResourceManager ^ProjectionMessages::ResourceManager::get()
		{
			if (Object::ReferenceEquals(resourceMan, nullptr))
			{
				System::Resources::ResourceManager ^temp = gcnew System::Resources::ResourceManager("TopoGraphicxGIS.Projections.ProjectionMessages", ProjectionMessages::typeid->Assembly);
				resourceMan = temp;
			}
			return resourceMan;
		}

		System::Globalization::CultureInfo ^ProjectionMessages::Culture::get()
		{
			return resourceCulture;
		}

		void ProjectionMessages::Culture::set(System::Globalization::CultureInfo ^value)
		{
			resourceCulture = value;
		}

		String ^ProjectionMessages::DuplicateTableName::get()
		{
			return ResourceManager->GetString("DuplicateTableName", resourceCulture);
		}

		String ^ProjectionMessages::Err1_NoArguments::get()
		{
			return ResourceManager->GetString("Err1_NoArguments", resourceCulture);
		}

		String ^ProjectionMessages::Err10_ZeroRecFlattening::get()
		{
			return ResourceManager->GetString("Err10_ZeroRecFlattening", resourceCulture);
		}

		String ^ProjectionMessages::Err11_LatitudeOutOfBounds::get()
		{
			return ResourceManager->GetString("Err11_LatitudeOutOfBounds", resourceCulture);
		}

		String ^ProjectionMessages::Err12_ESquareNegative::get()
		{
			return ResourceManager->GetString("Err12_ESquareNegative", resourceCulture);
		}

		String ^ProjectionMessages::Err13_NoMajorRadius::get()
		{
			return ResourceManager->GetString("Err13_NoMajorRadius", resourceCulture);
		}

		String ^ProjectionMessages::Err14_LatLonOutOfBounds::get()
		{
			return ResourceManager->GetString("Err14_LatLonOutOfBounds", resourceCulture);
		}

		String ^ProjectionMessages::Err15_InvalidXY::get()
		{
			return ResourceManager->GetString("Err15_InvalidXY", resourceCulture);
		}

		String ^ProjectionMessages::Err16_ImproperDMS::get()
		{
			return ResourceManager->GetString("Err16_ImproperDMS", resourceCulture);
		}

		String ^ProjectionMessages::Err17_NonConvergentRMeridDist::get()
		{
			return ResourceManager->GetString("Err17_NonConvergentRMeridDist", resourceCulture);
		}

		String ^ProjectionMessages::Err18_NonConvergentRPhi2::get()
		{
			return ResourceManager->GetString("Err18_NonConvergentRPhi2", resourceCulture);
		}

		String ^ProjectionMessages::Err19_TrigException::get()
		{
			return ResourceManager->GetString("Err19_TrigException", resourceCulture);
		}

		String ^ProjectionMessages::Err2_NoOptions::get()
		{
			return ResourceManager->GetString("Err2_NoOptions", resourceCulture);
		}

		String ^ProjectionMessages::Err20_ToleranceConditionError::get()
		{
			return ResourceManager->GetString("Err20_ToleranceConditionError", resourceCulture);
		}

		String ^ProjectionMessages::Err21_ConicLatitudeError::get()
		{
			return ResourceManager->GetString("Err21_ConicLatitudeError", resourceCulture);
		}

		String ^ProjectionMessages::Err22_Lat1TooLarge::get()
		{
			return ResourceManager->GetString("Err22_Lat1TooLarge", resourceCulture);
		}

		String ^ProjectionMessages::Err23_Lat1TooSmall::get()
		{
			return ResourceManager->GetString("Err23_Lat1TooSmall", resourceCulture);
		}

		String ^ProjectionMessages::Err24_Lat_tsTooLarge::get()
		{
			return ResourceManager->GetString("Err24_Lat_tsTooLarge", resourceCulture);
		}

		String ^ProjectionMessages::Err25_NoControlPtSeparation::get()
		{
			return ResourceManager->GetString("Err25_NoControlPtSeparation", resourceCulture);
		}

		String ^ProjectionMessages::Err26_ProjectionNotRotated::get()
		{
			return ResourceManager->GetString("Err26_ProjectionNotRotated", resourceCulture);
		}

		String ^ProjectionMessages::Err27_WorMTooSmall::get()
		{
			return ResourceManager->GetString("Err27_WorMTooSmall", resourceCulture);
		}

		String ^ProjectionMessages::Err28_LsatOutOfBounds::get()
		{
			return ResourceManager->GetString("Err28_LsatOutOfBounds", resourceCulture);
		}

		String ^ProjectionMessages::Err29_PathNotInRange::get()
		{
			return ResourceManager->GetString("Err29_PathNotInRange", resourceCulture);
		}

		String ^ProjectionMessages::Err3_NoColon::get()
		{
			return ResourceManager->GetString("Err3_NoColon", resourceCulture);
		}

		String ^ProjectionMessages::Err30_HTooSmall::get()
		{
			return ResourceManager->GetString("Err30_HTooSmall", resourceCulture);
		}

		String ^ProjectionMessages::Err31_KTooSmall::get()
		{
			return ResourceManager->GetString("Err31_KTooSmall", resourceCulture);
		}

		String ^ProjectionMessages::Err32_LatOutOfBounds::get()
		{
			return ResourceManager->GetString("Err32_LatOutOfBounds", resourceCulture);
		}

		String ^ProjectionMessages::Err33_InvalidLatitudes::get()
		{
			return ResourceManager->GetString("Err33_InvalidLatitudes", resourceCulture);
		}

		String ^ProjectionMessages::Err34_EllipticalRequired::get()
		{
			return ResourceManager->GetString("Err34_EllipticalRequired", resourceCulture);
		}

		String ^ProjectionMessages::Err35_InvalidUTMZone::get()
		{
			return ResourceManager->GetString("Err35_InvalidUTMZone", resourceCulture);
		}

		String ^ProjectionMessages::Err36_TchebyException::get()
		{
			return ResourceManager->GetString("Err36_TchebyException", resourceCulture);
		}

		String ^ProjectionMessages::Err37_ProjNotFound::get()
		{
			return ResourceManager->GetString("Err37_ProjNotFound", resourceCulture);
		}

		String ^ProjectionMessages::Err38_CorrectionNotFound::get()
		{
			return ResourceManager->GetString("Err38_CorrectionNotFound", resourceCulture);
		}

		String ^ProjectionMessages::Err39_NorMnotSpecified::get()
		{
			return ResourceManager->GetString("Err39_NorMnotSpecified", resourceCulture);
		}

		String ^ProjectionMessages::Err4_NotNamed::get()
		{
			return ResourceManager->GetString("Err4_NotNamed", resourceCulture);
		}

		String ^ProjectionMessages::Err40_InvalidN::get()
		{
			return ResourceManager->GetString("Err40_InvalidN", resourceCulture);
		}

		String ^ProjectionMessages::Err41_Lat1OrLat2Missing::get()
		{
			return ResourceManager->GetString("Err41_Lat1OrLat2Missing", resourceCulture);
		}

		String ^ProjectionMessages::Err42_Lat1EqualsLat2::get()
		{
			return ResourceManager->GetString("Err42_Lat1EqualsLat2", resourceCulture);
		}

		String ^ProjectionMessages::Err43_MeanLatError::get()
		{
			return ResourceManager->GetString("Err43_MeanLatError", resourceCulture);
		}

		String ^ProjectionMessages::Err44_CoordinateUnreadable::get()
		{
			return ResourceManager->GetString("Err44_CoordinateUnreadable", resourceCulture);
		}

		String ^ProjectionMessages::Err45_GeocentricMissingZ::get()
		{
			return ResourceManager->GetString("Err45_GeocentricMissingZ", resourceCulture);
		}

		String ^ProjectionMessages::Err46_UknownPMID::get()
		{
			return ResourceManager->GetString("Err46_UknownPMID", resourceCulture);
		}

		String ^ProjectionMessages::Err5_UknownProjection::get()
		{
			return ResourceManager->GetString("Err5_UknownProjection", resourceCulture);
		}

		String ^ProjectionMessages::Err6_EffectiveEccentricity1::get()
		{
			return ResourceManager->GetString("Err6_EffectiveEccentricity1", resourceCulture);
		}

		String ^ProjectionMessages::Err7_UknownUnitID::get()
		{
			return ResourceManager->GetString("Err7_UknownUnitID", resourceCulture);
		}

		String ^ProjectionMessages::Err8_Invalidboolean::get()
		{
			return ResourceManager->GetString("Err8_Invalidboolean", resourceCulture);
		}

		String ^ProjectionMessages::Err9_UknownEllipse::get()
		{
			return ResourceManager->GetString("Err9_UknownEllipse", resourceCulture);
		}

		String ^ProjectionMessages::IndexMismatch::get()
		{
			return ResourceManager->GetString("IndexMismatch", resourceCulture);
		}

		String ^ProjectionMessages::InverseShiftFailed::get()
		{
			return ResourceManager->GetString("InverseShiftFailed", resourceCulture);
		}

		String ^ProjectionMessages::InvShiftConvergeFailed::get()
		{
			return ResourceManager->GetString("InvShiftConvergeFailed", resourceCulture);
		}
	}
}
