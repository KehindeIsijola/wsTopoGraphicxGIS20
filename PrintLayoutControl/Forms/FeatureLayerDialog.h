#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Forms.dll Alpha
// Description:  The basic module for TopoGraphicxGIS.Forms version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.Forms.dll version 6.0
//
// The Initial Developer of this Original Code is Jiri Kadlec. Created 5/18/2009 3:36:37 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Drawing;

namespace TopoGraphicxGIS
{
	namespace Forms
	{


		/// <summary>
		/// This is a basic form which is displayed when the user double-clicks on a layer name
		/// in the legend
		/// </summary>
		public ref class FeatureLayerDialog : System::Windows::Forms::Form
		{
		private:
			TabControl ^tabControl1;
			TabPage ^tabSymbology;
			Panel ^pnlContent;
			PropertyGrid ^propertyGrid1;
			TabPage ^tabDetails;
			FeatureCategoryControl ^_featureCategoryControl;
			Panel ^panel1;
			DialogButtons ^dialogButtons1;


			#pragma region Events
			/// <summary>
			/// Occurs when the apply changes situation forces the symbology to become updated.
			/// </summary>
		public:
			event EventHandler ^ChangesApplied;

			#pragma endregion

			#pragma region Private Variables

		private:
			IFeatureLayer ^_layer;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of LayerDialog
			/// </summary>
		public:
			FeatureLayerDialog();

			/// <summary>
			/// Creates a new instance of LayerDialog form to display the symbology and
			/// other properties of the specified feature layer
			/// </summary>
			/// <param name="selectedLayer">the specified feature layer that is
			/// modified using this form</param>
			FeatureLayerDialog(IFeatureLayer ^selectedLayer);

		private:
			void Configure();



			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties



			#pragma endregion

			#pragma region Event Handlers


			#pragma endregion

			#pragma region Protected Methods



			#pragma endregion

			#pragma region Component Designer generated code

			void InitializeComponent();

			void dialogButtons1_ApplyClicked(Object ^sender, EventArgs ^e);

			void dialogButtons1_CancelClicked(Object ^sender, EventArgs ^e);

			#pragma endregion





			/// <summary>
			/// Forces changes to be written from the copy symbology to
			/// the original, updating the map display.
			/// </summary>
		public:
			void ApplyChanges();

			/// <summary>
			/// Occurs during apply changes operations and is overrideable in subclasses
			/// </summary>
		protected:
			virtual void OnApplyChanges();

		private:
			void dialogButtons1_OkClicked(Object ^sender, EventArgs ^e);

		};
	}
}
