using namespace System;

#include "LabelCategory.h"
#include "ILabelSymbolizer.h"
#include "LabelSymbolizer.h"

using namespace System::Drawing;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		LabelCategory::LabelCategory()
		{
			_symbolizer = gcnew LabelSymbolizer();
			_selectionSymbolizer = gcnew LabelSymbolizer();
			_selectionSymbolizer->FontColor = Color::Cyan;
		}

		Object ^LabelCategory::Clone()
		{
			return Copy();
		}

		LabelCategory ^LabelCategory::Copy()
		{
			LabelCategory ^result = dynamic_cast<LabelCategory^>(MemberwiseClone());
			if (result == nullptr)
			{
				return nullptr;
			}
			result->Symbolizer = Symbolizer->Copy();
			result->SelectionSymbolizer = SelectionSymbolizer->Copy();
			return result;
		}

		ILabelCategory ^LabelCategory::ILabelCategory_Copy()
		{
			return Copy();
		}

		String ^LabelCategory::ToString()
		{
			return _name;
		}

		String ^LabelCategory::FilterExpression::get()
		{
			return _filterExpression;
		}

		void LabelCategory::FilterExpression::set(String ^value)
		{
			_filterExpression = value;
		}

		String ^LabelCategory::Expression::get()
		{
			return _expression;
		}

		void LabelCategory::Expression::set(String ^value)
		{
			_expression = value;
		}

		String ^LabelCategory::Name::get()
		{
			return _name;
		}

		void LabelCategory::Name::set(String ^value)
		{
			_name = value;
		}

		ILabelSymbolizer ^LabelCategory::Symbolizer::get()
		{
			return _symbolizer;
		}

		void LabelCategory::Symbolizer::set(ILabelSymbolizer ^value)
		{
			_symbolizer = value;
		}

		ILabelSymbolizer ^LabelCategory::SelectionSymbolizer::get()
		{
			return _selectionSymbolizer;
		}

		void LabelCategory::SelectionSymbolizer::set(ILabelSymbolizer ^value)
		{
			_selectionSymbolizer = value;
		}
	}
}
