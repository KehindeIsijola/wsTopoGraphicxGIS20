#include "FeatureEditorSettings.h"
#include "IFeatureSymbolizer.h"

using namespace System;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		FeatureEditorSettings::FeatureEditorSettings()
		{
			_useGradient = true;
			_gradientAngle = -45;
			_startSize = 5;
			_endSize = 20;
		}

		ClassificationTypes FeatureEditorSettings::ClassificationType::get()
		{
			return _classificationType;
		}

		void FeatureEditorSettings::ClassificationType::set(ClassificationTypes value)
		{
			_classificationType = value;
		}

		double FeatureEditorSettings::EndSize::get()
		{
			return _endSize;
		}

		void FeatureEditorSettings::EndSize::set(double value)
		{
			_endSize = value;
		}

		String ^FeatureEditorSettings::FieldName::get()
		{
			return _fieldName;
		}

		void FeatureEditorSettings::FieldName::set(String ^value)
		{
			_fieldName = value;
		}

		String ^FeatureEditorSettings::NormField::get()
		{
			return _normField;
		}

		void FeatureEditorSettings::NormField::set(String ^value)
		{
			_normField = value;
		}

		int FeatureEditorSettings::GradientAngle::get()
		{
			return _gradientAngle;
		}

		void FeatureEditorSettings::GradientAngle::set(int value)
		{
			_gradientAngle = value;
		}

		double FeatureEditorSettings::StartSize::get()
		{
			return _startSize;
		}

		void FeatureEditorSettings::StartSize::set(double value)
		{
			_startSize = value;
		}

		IFeatureSymbolizer ^FeatureEditorSettings::TemplateSymbolizer::get()
		{
			return _templateSymbolizer;
		}

		void FeatureEditorSettings::TemplateSymbolizer::set(IFeatureSymbolizer ^value)
		{
			_templateSymbolizer = value;
		}

		bool FeatureEditorSettings::UseGradient::get()
		{
			return _useGradient;
		}

		void FeatureEditorSettings::UseGradient::set(bool value)
		{
			_useGradient = value;
		}

		bool FeatureEditorSettings::UseSizeRange::get()
		{
			return _useSizeRange;
		}

		void FeatureEditorSettings::UseSizeRange::set(bool value)
		{
			_useSizeRange = value;
		}
	}
}
