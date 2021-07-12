#include "Pattern.h"
#include "../../Lines/ILineSymbolizer.h"
#include "../../Lines/LineSymbolizer.h"
#include "GradientPattern.h"
#include "PicturePattern.h"
#include "SimplePattern.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Drawing::Design;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Forms;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		Pattern::Pattern()
		{
			_outline = gcnew LineSymbolizer();
			_outline->ItemChanged += _outline_ItemChanged;
			_useOutline = true;
		}

		void Pattern::_outline_ItemChanged(Object ^sender, EventArgs ^e)
		{
			OnItemChanged();
		}

		Pattern::Pattern(PatternTypes type)
		{
			SetType(type);
		}

		RectangleF ^Pattern::Bounds::get()
		{
			return _bounds;
		}

		void Pattern::Bounds::set(RectangleF ^value)
		{
			_bounds = value;
		}

		Color ^Pattern::GetFillColor()
		{
			return Color::Gray;
		}

		void Pattern::SetFillColor(Color ^color)
		{
			// Overridden in child classes
		}

		void Pattern::CopyOutline(IPattern ^source)
		{
			if (_innerPattern != nullptr)
			{
				_innerPattern->CopyOutline(source);
				return;
			}
			_outline = source->Outline->Copy();
			_useOutline = source->UseOutline;
		}

		void Pattern::FillPath(Graphics ^g, GraphicsPath ^gp)
		{
			if (_innerPattern != nullptr)
			{
				_innerPattern->FillPath(g, gp);
				return;
			}
			// Does nothing by default, and must be handled in sub-classes
		}

		void Pattern::DrawPath(Graphics ^g, GraphicsPath ^gp, double scaleWidth)
		{
			if (_innerPattern != nullptr)
			{
				_innerPattern->DrawPath(g, gp, scaleWidth);
				return;
			}
			if (_useOutline && _outline != nullptr)
			{
				_outline->DrawPath(g, gp, scaleWidth);
			}
		}

		ILineSymbolizer ^Pattern::Outline::get()
		{
			return _innerPattern != nullptr ? _innerPattern->Outline : _outline;
		}

		void Pattern::Outline::set(ILineSymbolizer ^value)
		{
			if (_innerPattern != nullptr)
			{
				_innerPattern->Outline = value;
			}
			_outline = value;
		}

		PatternTypes Pattern::PatternType::get()
		{
			if (_innerPattern != nullptr)
			{
				return _innerPattern->PatternType;
			}
			return _patternType;
		}

		void Pattern::PatternType::set(PatternTypes value)
		{
			// Sub-classes will have a null inner pattern that is defined by setting this.
			if (_innerPattern == nullptr)
			{
				_patternType = value;
				return;
			}
			// When behaving as a wrapper, the inner pattern should be something other than null.
			SetType(value);
		}

		bool Pattern::UseOutline::get()
		{
			if (_innerPattern != nullptr)
			{
				return _innerPattern->UseOutline;
			}
			return _useOutline;
		}

		void Pattern::UseOutline::set(bool value)
		{
			if (_innerPattern != nullptr)
			{
				_innerPattern->UseOutline = value;
				return;
			}
			_useOutline = value;

		}

		void Pattern::OnItemChanged()
		{
			ItemChanged(this, gcnew EventArgs());
		}

		void Pattern::OnRemoveItem()
		{
			RemoveItem(this, gcnew EventArgs());
		}

		void Pattern::SetType(PatternTypes type)
		{
			_patternType = type;
			IPattern ^result = nullptr;
			switch (type)
			{
				case PatternTypes::Gradient:
					result = gcnew GradientPattern();
					break;
				case PatternTypes::Line:
					break;
				case PatternTypes::Marker:
					break;
				case PatternTypes::Picture:
					result = gcnew PicturePattern();
					break;
				case PatternTypes::Simple:
					result = gcnew SimplePattern();
					break;
			}
			if (result != nullptr)
			{
				result->Outline = _innerPattern->Outline;
			}
			_innerPattern = result;
		}
	}
}
