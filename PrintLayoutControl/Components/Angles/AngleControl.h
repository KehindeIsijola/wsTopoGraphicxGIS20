#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class AnglePicker; } }

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Data;
using namespace System::Linq;
using namespace System::Text;
using namespace System::Windows::Forms;

namespace TopoGraphicxGIS
{
	namespace Components
	{
		/// <summary>
		/// A user control for specifying angles
		/// </summary>
		[DefaultEvent("AngleChanged"), ToolboxBitmap(AngleControl::typeid, "Angles.AngleControl.ico")]
		public ref class AngleControl : UserControl
		{
			#pragma region Events

			/// <summary>
			/// Occurs when the angle changes either by the picker or the textbox.
			/// </summary>
		public:
			event EventHandler ^AngleChanged;

			/// <summary>
			/// Occurs when the mouse up event occurs on the picker
			/// </summary>
			event EventHandler ^AngleChosen;

			#pragma endregion

			#pragma region Private Variables

			/// <summary> 
			/// Required designer variable.
			/// </summary>
		private:
			System::ComponentModel::IContainer ^components = nullptr;

			AnglePicker ^anglePicker1;
			NumericUpDown ^nudAngle;
			System::Windows::Forms::Label ^lblText;

			#pragma endregion

			#pragma region Component Designer generated code

			/// <summary> 
			/// Required method for Designer support - do not modify 
			/// the contents of this method with the code editor.
			/// </summary>
		public:
			virtual ~AngleControl()
			{
				this->DisposeObject(true);
			}

		private protected:
			!AngleControl()
			{
				this->DisposeObject(false);
			}

		private:
			void InitializeComponent();

			#pragma endregion


			#pragma region Constructors
			/// <summary>
			/// A user control designed to allow an angle to be chosen
			/// </summary>
		public:
			AngleControl();


		private:
			void Configure();

			void anglePicker1_AngleChosen(Object ^sender, EventArgs ^e);


			#pragma endregion

			/// <summary>
			/// Gets or sets the integer angle in degrees.
			/// </summary>
		public:
			[Description("Gets or sets the integer angle in degrees")]
			property int Angle
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets a boolean indicating if the values should increase in the 
			/// clockwise direction instead of the counter clockwise direction
			/// </summary>
			[Description("Gets or sets a boolean indicating if the values should increase in the clockwise direction instead of the counter clockwise direction")]
			property bool Clockwise
			{
				bool get();
				void set(bool value);
			}



			/// <summary>
			/// Gets or sets the base Knob Color
			/// </summary>
			[Description("Gets or sets the color to use as the base color for drawing the knob.")]
			property Color ^KnobColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the start angle in degrees measured counter clockwise from the X axis.
			/// For instance, for an azimuth angle that starts at the top, this should be set to 90.
			/// </summary>
			[Description("Gets or sets the start angle in degrees measured counter clockwise from the X axis.  For instance, for an azimuth angle that starts at the top, this should be set to 90.")]
			property int StartAngle
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the string text for this control.
			/// </summary>
			[Description("Gets or sets the string text for this control.")]
			property String ^Caption
			{
				String ^get();
				void set(String ^value);
			}

			#pragma region Protected Methods

			/// <summary> 
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		private:
			void DisposeObject(bool disposing);


			/// <summary>
			/// Fires the angle changed event
			/// </summary>
		protected:
			virtual void OnAngleChanged();

			/// <summary>
			/// fires an event once the mouse has been released.
			/// </summary>
			virtual void OnAngleChosen();


			#pragma endregion


		private:
			void nudAngle_ValueChanged(Object ^sender, EventArgs ^e);

			void anglePicker1_AngleChanged(Object ^sender, EventArgs ^e);


		};
	}
}
