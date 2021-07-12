#pragma once
#include "ColorRangeEventArgs.h"
#include "../GradientControls/TwoColorSlider.h"
#include "../GradientControls/HueSlider.h"
#include "../ColorControls/ColorButton.h"
#include "../RampSlider.h"
#include "C:/TopoGraphicxGIS20/PrintLayoutControl/stdafx.h"
#include "/TopoGraphicxGIS20/Main/Global.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class ColorRangeEventArgs; } }
namespace TopoGraphicxGIS { namespace Components { ref class TwoColorSlider; } }
namespace TopoGraphicxGIS { namespace Components { ref class HueSlider; } }
namespace TopoGraphicxGIS { namespace Components { ref class ColorButton; } }
namespace TopoGraphicxGIS { namespace Components { ref class RampSlider; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 10/6/2009 8:53:01 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Main;
//using namespace TopoGraphicxGIS::Drawing;

namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// TabColorControl
		/// </summary>
		[DefaultEvent("ColorChanged")]
		public ref class TabColorControl : UserControl
		{
			#pragma region Events

			/// <summary>
			/// Occurs when the color is changed.
			/// </summary>
		public:
			event EventHandler<ColorRangeEventArgs^> ^ColorChanged;

			#pragma endregion

			#pragma region Private Variables

		private:
			GroupBox ^groupBox1;
			TabControl ^tabColorRange;
			TabPage ^tabHSL;
			Button ^btnReverseLight;
			Button ^btnReverseSat;
			Button ^btnReverseHue;
			TwoColorSlider ^sldLightness;
			TwoColorSlider ^sldSaturation;
			Button ^btnHueShift;
			HueSlider ^sldHue;
			Label ^lblHueRange;
			Label ^lblSaturationRange;
			Label ^lblLightnessRange;
			TabPage ^tabRGB;
			Label ^lblEndColor;
			Label ^lblStartColor;
			ColorButton ^cbEndColor;
			ColorButton ^cbStartColor;
			CheckBox ^chkUseColorRange;

			Color ^_startColor;
			Color ^_endColor;
			bool _hsl = false;
			int _hueShift = 0;
			bool _ignoreUpdates = false;
			Timer ^tmrHueShift;
			int _startHue = 0;
			float _startSat = 0;
			float _startLight = 0;
			int _endHue = 0;
			float _endSat = 0;
			RampSlider ^rampSlider1;
			RampSlider ^rampSlider2;
			float _endLight = 0;
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of TabColorControl
			/// </summary>
		public:
			virtual ~TabColorControl()
			{
				this->DisposeObject(true);
			}

		private protected:
			!TabColorControl()
			{
				this->DisposeObject(false);
			}

		public:
			TabColorControl();

		private:
			void Configure();

			#pragma endregion



			#pragma region Methods


			/// <summary>
			/// Initializes a new instance of this control using the specified values.
			/// </summary>
			/// <param name="args">The ColorRangeEventArgs that stores the initial values.</param>
		public:
			void Initialize(ColorRangeEventArgs ^args);

		private:
			void SetStartHSL();

			void SetEndHSL();

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the start color, which controls the RGB start colors and the HSL left ranges
			/// </summary>
		public:
			[Category("Colors"), Description("Gets or sets the start color, which controls the RGB colors and the HSL range")]
			property Color ^StartColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the end color, which controls the RGB end color and the right HSL ranges
			/// </summary>
			[Category("Colors"), Description("Gets or sets the end color, which controls the RGB end color and the right HSL ranges")]
			property Color ^EndColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the integer hue shift marking how much the hue slider should be shifted
			/// </summary>
			[Category("Behavior"), Description("Gets or sets the integer hue shift marking how much the hue slider should be shifted")]
			property int HueShift
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets a boolean indicating whether or not the hue range is to be used.
			/// </summary>
			[Category("Behavior"), Description("Gets or sets a boolean indicating whether or not the hue range is to be used.")]
			property bool UseRangeChecked
			{
				bool get();
				void set(bool value);
			}

			#pragma endregion

			#pragma region Windows Form Designer generated code

		private:
			IContainer ^components;

			/// <summary>
			/// Disposes the unmanaged memory or controls
			/// </summary>
			/// <param name="disposing"></param>
			void DisposeObject(bool disposing);

			void InitializeComponent();



			#pragma endregion

			void btnHueShift_MouseUp(Object ^sender, MouseEventArgs ^e);

			void btnHueShift_MouseDown(Object ^sender, MouseEventArgs ^e);

			void sldHue_PositionChanging(Object ^sender, EventArgs ^e);

			void tmrHueShift_Tick(Object ^sender, EventArgs ^e);

			void btnReverseHue_Click(Object ^sender, EventArgs ^e);

			void btnReverseSat_Click(Object ^sender, EventArgs ^e);

			void btnReverseLight_Click(Object ^sender, EventArgs ^e);

			void sldSaturation_PositionChanging(Object ^sender, EventArgs ^e);

			void sldLightness_PositionChanging(Object ^sender, EventArgs ^e);

			void cbStartColor_ColorChanged(Object ^sender, EventArgs ^e);

			void cbEndColor_ColorChanged(Object ^sender, EventArgs ^e);

			// Reads the current control settings to the cached values.
			void SetHSL();

			// Updates 
			void SetRGB();


			void UpdateControls();

			/// <summary>
			/// Fires the ColorChanged event
			/// </summary>
		protected:
			virtual void OnColorChanged();

		private:
			void chkUseColorRange_CheckedChanged(Object ^sender, EventArgs ^e);












		};
	}
}
