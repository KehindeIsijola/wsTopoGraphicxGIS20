#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class SizeRangeEventArgs; } }
namespace TopoGraphicxGIS { namespace Components { ref class PointSymbolView; } }
namespace TopoGraphicxGIS { namespace Components { ref class LineSymbolView; } }
namespace TopoGraphicxGIS { namespace Components { ref class FeatureSizeRange; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 10/5/2009 2:06:00 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************


using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Forms;


namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// PointSizeRangeControl
		/// </summary>
		[DefaultEvent("SizeRangeChanged")]
		public ref class FeatureSizeRangeControl : UserControl
		{
			/// <summary>
			/// Occurs when either the sizes or the template has changed.
			/// </summary>
		public:
			event EventHandler<SizeRangeEventArgs^> ^SizeRangeChanged;


		private:
			NumericUpDown ^nudStart;
			NumericUpDown ^nudEnd;
			Label ^label1;
			GroupBox ^grpSizeRange;
			Label ^label2;
			CheckBox ^chkSizeRange;
			Button ^btnEdit;
			#pragma region Private Variables

			IContainer ^components;
			TrackBar ^trkEnd;
			TrackBar ^trkStart;
			IFeatureScheme ^_scheme;

			PointSymbolView ^psvEnd;
			PointSymbolView ^psvStart;

			LineSymbolView ^lsvEnd;
			LineSymbolView ^lsvStart;

			FeatureSizeRange ^_sizeRange;
			bool _ignore = false;
			DetailedPointSymbolDialog ^_pointDialog;
			DetailedLineSymbolDialog ^_lineDialog;
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of PointSizeRangeControl
			/// </summary>
		public:
			virtual ~FeatureSizeRangeControl()
			{
				this->DisposeObject(true);
			}

		private protected:
			!FeatureSizeRangeControl()
			{
				this->DisposeObject(false);
			}

		public:
			FeatureSizeRangeControl();

		private:
			void _lineDialog_ChangesApplied(Object ^sender, EventArgs ^e);

			void _pointDialog_ChangesApplied(Object ^sender, System::EventArgs ^e);

			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties



			/// <summary>
			/// Gets or sets the point scheme to work with.
			/// </summary>
		public:
			property IFeatureScheme ^Scheme
			{
				IFeatureScheme ^get();
				void set(IFeatureScheme ^value);
			}

			#pragma endregion

			#pragma region Windows Form Designer generated code

			/// <summary>
			/// Handles the dispose situation.
			/// </summary>
			/// <param name="disposing"></param>
		private:
			void DisposeObject(bool disposing);



			void InitializeComponent();
			#pragma endregion

			/// <summary>
			/// Initializes this point size range control
			/// </summary>
			/// <param name="args"></param>
		public:
			void Initialize(SizeRangeEventArgs ^args);

			/// <summary>
			/// Gets or sets the point Size Range, which controls the symbolizer, 
			/// as well as allowing the creation of a dynamically sized version
			/// of the symbolizer.
			/// </summary>
			property FeatureSizeRange ^SizeRange
			{
				FeatureSizeRange ^get();
				void set(FeatureSizeRange ^value);
			}





		private:
			void nudStart_ValueChanged(Object ^sender, System::EventArgs ^e);

			/// <summary>
			/// Handles the inter-connectivity of the various controls and updates
			/// them all to match the latest value.
			/// </summary>
		public:
			void UpdateControls();

		private:
			void nudEnd_ValueChanged(Object ^sender, System::EventArgs ^e);

			void trkEnd_Scroll(Object ^sender, System::EventArgs ^e);

			void trkStart_Scroll(Object ^sender, System::EventArgs ^e);

			void chkSizeRange_CheckedChanged(Object ^sender, System::EventArgs ^e);

			void btnEdit_Click(Object ^sender, System::EventArgs ^e);


			/// <summary>
			/// Fires the SizeRangeChanged event args
			/// </summary>
		protected:
			virtual void OnSizeRangeChanged();

		};
	}
}
