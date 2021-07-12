#include "AngleTextBox.h"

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

		AngleTextBox::AngleTextBox()
		{
			_minAngle = -360;
			_maxAngle = 360;
		}

		int AngleTextBox::Angle::get()
		{
			return _angle;
		}

		void AngleTextBox::Angle::set(int value)
		{
			_angle = value;
			Text = value.ToString();
		}

		int AngleTextBox::MinAngle::get()
		{
			return _minAngle;
		}

		void AngleTextBox::MinAngle::set(int value)
		{
			_minAngle = value;
			NormalToolTipText = "Enter an integer degree between " + _minAngle.ToString() + " and " + _maxAngle.ToString() + ".";

		}

		int AngleTextBox::MaxAngle::get()
		{
			return _maxAngle;
		}

		void AngleTextBox::MaxAngle::set(int value)
		{
			_maxAngle = value;
			NormalToolTipText = "Enter an integer degree between " + _minAngle.ToString() + " and " + _maxAngle.ToString() + ".";
		}

		void AngleTextBox::OnTextChanged(EventArgs ^e)
		{
			if (int::TryParse(Text, _angle) == false)
			{
				ErrorMessage = "The text entered into the " + MessageName + " could not be parsed into an integer.";

			}
			else
			{
				if (_angle > 360 || _angle < -360)
				{
					_angle = _angle % 360;
				}
				if (_angle < _minAngle || _angle > _maxAngle)
				{
					ErrorMessage = "The value entered into the " + MessageName + " was outside the valid range from " + _minAngle.ToString() + " to " + _maxAngle.ToString();

				}
				else
				{
					ClearError();
				}

				OnAngleChanged(gcnew EventArgs());
			}
			ValidTextBox::OnTextChanged(e);
		}

		void AngleTextBox::OnAngleChanged(EventArgs ^e)
		{
			AngleChanged(this, e);
		}
	}
}
