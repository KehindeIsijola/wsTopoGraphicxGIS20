#include "ValidTextBox.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Text;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		ValidTextBox::ValidTextBox()
		{
			_errorBackgroundColor = Color::Salmon;
			_normalBackgroundColor = Color::White;
			BackColor = Color::White;
			_toolTip = gcnew ToolTip();
			_normalToolTipText = "Enter a value.";
			_toolTip->SetToolTip(this, _normalToolTipText);
			_errorMessage = "No Error.";
		}

		String ^ValidTextBox::NormalToolTipText::get()
		{
			return _normalToolTipText;
		}

		void ValidTextBox::NormalToolTipText::set(String ^value)
		{
			_normalToolTipText = value;
		}

		bool ValidTextBox::HasError::get()
		{
			return _hasError;
		}

		void ValidTextBox::HasError::set(bool value)
		{
			_hasError = value;
		}

		String ^ValidTextBox::ErrorMessage::get()
		{
			return _errorMessage;
		}

		void ValidTextBox::ErrorMessage::set(String ^value)
		{
			_errorMessage = value;
			_hasError = true;
			BackColor = ErrorBackgroundColor;
			_toolTip->SetToolTip(this, _errorMessage);
		}

		void ValidTextBox::ClearError()
		{
			_errorMessage = "No Error.";
			_hasError = false;
			BackColor = NormalBackgroundColor;
			_toolTip->SetToolTip(this, _normalToolTipText);
		}

		String ^ValidTextBox::MessageName::get()
		{
			return _name;
		}

		void ValidTextBox::MessageName::set(String ^value)
		{
			_name = value;
		}

		Color ^ValidTextBox::BackColor::get()
		{
			return TextBox::BackColor;
		}

		void ValidTextBox::BackColor::set(Color ^value)
		{
			TextBox::BackColor = value;
		}

		Color ^ValidTextBox::ErrorBackgroundColor::get()
		{
			return _errorBackgroundColor;
		}

		void ValidTextBox::ErrorBackgroundColor::set(Color ^value)
		{
			_errorBackgroundColor = value;
		}

		Color ^ValidTextBox::NormalBackgroundColor::get()
		{
			return _normalBackgroundColor;
		}

		void ValidTextBox::NormalBackgroundColor::set(Color ^value)
		{
			_normalBackgroundColor = value;
		}
	}
}
