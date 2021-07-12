#include "ShadedRelief.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing::Design;
using namespace TopoGraphicxGIS::Forms;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		ShadedRelief::ShadedRelief() : ShadedRelief(ElevationScenarios::ElevationFeet_ProjectionDegrees)
		{

		}

		ShadedRelief::ShadedRelief(ElevationScenarios scenario)
		{
			// These scenarios just give a quick approximate calc for the elevation factor
			switch (scenario)
			{
				case ElevationScenarios::ElevationCentiMeters_ProjectionDegrees:
					_elevationFactor = 1.0F / (160934.4F * 69.0F);
					break;
				case ElevationScenarios::ElevationCentiMeters_ProjectionFeet:
					_elevationFactor = 0.0328084F;
					break;
				case ElevationScenarios::ElevationCentiMeters_ProjectionMeters:
					_elevationFactor = 1.0F / 100.0F;
					break;
				case ElevationScenarios::ElevationFeet_ProjectionDegrees:
					_elevationFactor = 1.0F / (5280.0F * 69.0F);
					break;
				case ElevationScenarios::ElevationFeet_ProjectionFeet:
					_elevationFactor = 1.0F;
					break;
				case ElevationScenarios::ElevationFeet_ProjectionMeters:
					_elevationFactor = 1.0F / 3.28F;
					break;
				case ElevationScenarios::ElevationMeters_ProjectionDegrees:
					_elevationFactor = 1.0F / (1609.0F * 69.0F);
					break;
				case ElevationScenarios::ElevationMeters_ProjectionFeet:
					_elevationFactor = 1.0F * 3.28F;
					break;
				case ElevationScenarios::ElevationMeters_ProjectionMeters:
					_elevationFactor = 1.0F;
					break;

			}

			// Light direction is SouthEast at about 45 degrees up
			_zenithAngle = 45;
			_lightDirection = 45;

			_lightIntensity = .7F;
			_ambientIntensity = .8F;
			_extrusion = 5;
			//_elevationFactor = 0.0000027F;
			_isUsed = false;
			_hasChanged = false;

		}

		FloatVector3 ^ShadedRelief::GetLightDirection()
		{
			double angle = LightDirection * Math::PI / 180;
			double zAngle = ZenithAngle * Math::PI / 180;
			double x = Math::Sin(angle) * Math::Cos(zAngle);
			double y = Math::Cos(angle) * Math::Cos(zAngle);
			double z = Math::Sin(zAngle);
			return gcnew FloatVector3(safe_cast<float>(x), safe_cast<float>(y), safe_cast<float>(z));
		}

		float ShadedRelief::AmbientIntensity::get()
		{
			return _ambientIntensity;
		}

		void ShadedRelief::AmbientIntensity::set(float value)
		{
			_ambientIntensity = value;
			_hasChanged = true;
			OnShadingChanged();
		}

		float ShadedRelief::ElevationFactor::get()
		{
			return _elevationFactor;
		}

		void ShadedRelief::ElevationFactor::set(float value)
		{
			_elevationFactor = value;
			_hasChanged = true;
			OnShadingChanged();
		}

		float ShadedRelief::Extrusion::get()
		{
			return _extrusion;
		}

		void ShadedRelief::Extrusion::set(float value)
		{
			_extrusion = value;
			_hasChanged = true;
			OnShadingChanged();
		}

		bool ShadedRelief::IsUsed::get()
		{
			return _isUsed;
		}

		void ShadedRelief::IsUsed::set(bool value)
		{
			_isUsed = value;
			OnShadingChanged();
		}

		double ShadedRelief::ZenithAngle::get()
		{
			return _zenithAngle;
		}

		void ShadedRelief::ZenithAngle::set(double value)
		{
			_zenithAngle = value;
			_hasChanged = true;
			OnShadingChanged();
		}

		double ShadedRelief::LightDirection::get()
		{
			return _lightDirection;
		}

		void ShadedRelief::LightDirection::set(double value)
		{
			_lightDirection = value;
			_hasChanged = true;
			OnShadingChanged();
		}

		float ShadedRelief::LightIntensity::get()
		{
			return _lightIntensity;
		}

		void ShadedRelief::LightIntensity::set(float value)
		{
			_lightIntensity = value;
			_hasChanged = true;
			OnShadingChanged();
		}

		bool ShadedRelief::HasChanged::get()
		{
			return _hasChanged;
		}

		void ShadedRelief::HasChanged::set(bool value)
		{
			_hasChanged = value;
			OnShadingChanged();
		}

		void ShadedRelief::OnShadingChanged()
		{
			ShadingChanged(this, gcnew EventArgs());
		}
	}
}
