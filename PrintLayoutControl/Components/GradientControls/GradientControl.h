#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class ColorLever; } }
namespace TopoGraphicxGIS { namespace Components { ref class GradientSlider; } }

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
		/// A Control that can be used to create custom gradients.
		/// </summary>
		[ToolboxBitmap(GradientControl::typeid, "UserControl.ico"), DefaultEvent("GradientChanging")]
		public ref class GradientControl : UserControl
		{
			#pragma region Events

			/// <summary>
			/// Occurs when the gradient is updated to its final value when the sliders or levers are released.
			/// </summary>
		public:
			event EventHandler ^GradientChanged;

			/// <summary>
			/// Occurs when the gradient changes as the result of a sliding action, either from the dragging of a slider or else
			/// the dragging of a lever.
			/// </summary>
			event EventHandler ^GradientChanging;

			#pragma endregion

			#pragma region Private Variables

			/// <summary> 
			/// Required designer variable.
			/// </summary>
		private:
			System::ComponentModel::IContainer ^components = nullptr;
			ColorLever ^leverMinimum;
			GradientSlider ^gradientSlider1;
			ColorLever ^leverMaximum;

			#pragma endregion

			#pragma region Component Designer generated code

			/// <summary> 
			/// Required method for Designer support - do not modify 
			/// the contents of this method with the code editor.
			/// </summary>
		public:
			virtual ~GradientControl()
			{
				this->DisposeObject(true);
			}

		private protected:
			!GradientControl()
			{
				this->DisposeObject(false);
			}

		private:
			void InitializeComponent();



			#pragma endregion

			/// <summary>
			/// Creates a new instance of a Gradient Control
			/// </summary>
		public:
			GradientControl();

			/// <summary>
			/// Gets or sets the position of the minimum handle
			/// </summary>
			property float StartValue
			{
				float get();
				void set(float value);
			}

			/// <summary>
			/// Gets or sets the position of the maximum handle
			/// </summary>
			property float EndValue
			{
				float get();
				void set(float value);
			}

			/// <summary>
			/// Gets or sets the minimum color
			/// </summary>
			[Description("Gets or sets the color associated with the minimum side of the gradient slider.")]
			property Color ^MinimumColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the maximum color
			/// </summary>
			[Description("Gets or sets the color associated with the maximum side of the gradient slider.")]
			property Color ^MaximumColor
			{
				Color ^get();
				void set(Color ^value);

			}

			/// <summary>
			/// Gets or sets a boolean that determine whether the sliders are enabled on the gradient control.
			/// Disabling the sliders will prevent them from being drawn or changed, and will automatically
			/// set the values to minimum and maximumum.
			/// </summary>
			[Description("Gets or sets a boolean that determine whether the sliders are enabled on the gradient control. Disabling the sliders will prevent them from being drawn or changed, and will automatically set the values to minimum and maximumum.")]
			property bool SlidersEnabled
			{
				bool get();
				void set(bool value);
			}

			#pragma region Protected Methods

			/// <summary> 
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		private:
			void DisposeObject(bool disposing);

			/// <summary>
			/// Fires the Gradient Changed event
			/// </summary>
		protected:
			virtual void OnGradientChanged();

			/// <summary>
			/// Fires the Gradient Changing event
			/// </summary>
			virtual void OnGradientChanging();


			#pragma endregion

		private:
			void leverMinimum_ColorChanging(Object ^sender, EventArgs ^e);

			void leverMaximum_ColorChanging(Object ^sender, EventArgs ^e);

			void leverMaximum_ColorChanged(Object ^sender, EventArgs ^e);

			void leverMinimum_ColorChanged(Object ^sender, EventArgs ^e);

			void gradientSlider1_PositionChanging(Object ^sender, EventArgs ^e);

			void gradientSlider1_PositionChanged(Object ^sender, EventArgs ^e);



		};
	}
}
