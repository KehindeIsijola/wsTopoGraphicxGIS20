#pragma once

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/27/2009 4:59:03 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Drawing;
using namespace System::Windows::Forms::Design;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// DynamicVisibilityControl
		/// </summary>
		[ToolboxBitmap(DoubleBox::typeid, "UserControl.ico")]
		public ref class DynamicVisibilityControl : UserControl
		{



			#pragma region Private Variables

		private:
			bool _useDynamicVisibility = false;
			double _dynamicVisibilityWidth = 0;
			ILayer ^_layer;
			IEnvelope ^_grabExtents;

			CheckBox ^chkUseDynamicVisibility;
			Button ^btnGrabExtents;
			IWindowsFormsEditorService ^_dialogProvider;
			/// <summary> 
			/// Required designer variable.
			/// </summary>
			System::ComponentModel::IContainer ^components;


			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of DynamicVisibilityControl.  Note,
			/// this default constructor won't be able to grab the extents
			/// from a layer, but instead will use the "grab extents"
			/// </summary>
		public:
			virtual ~DynamicVisibilityControl()
			{
				this->DisposeObject(true);
			}

		private protected:
			!DynamicVisibilityControl()
			{
				this->DisposeObject(false);
			}

		public:
			DynamicVisibilityControl();

			/// <summary>
			/// The true constructor
			/// </summary>
			/// <param name="dialogProvider">Service that may have launched this control</param>
			/// <param name="layer">the layer that this property is being adjusted on</param>
			DynamicVisibilityControl(IWindowsFormsEditorService ^dialogProvider, ILayer ^layer);

			#pragma endregion


			#pragma region Component Designer generated code

			/// <summary> 
			/// Required method for Designer support - do not modify 
			/// the contents of this method with the code editor.
			/// </summary>
		private:
			void InitializeComponent();

			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties



			/// <summary>
			/// Gets or sets the geographic width where the layer content becomes visible again.
			/// </summary>
		public:
			property double DynamicVisibilityWidth
			{
				double get();
				void set(double value);
			}

			/// <summary>
			/// If a layer is not provided, the DynamicVisibilityExtents
			/// will be set to the grab extents instead.
			/// </summary>
			property IEnvelope ^GrabExtents
			{
				IEnvelope ^get();
				void set(IEnvelope ^value);
			}

			/// <summary>
			/// Gets or sets a boolean corresponding 
			/// </summary>
			property bool UseDynamicVisibility
			{
				bool get();
				void set(bool value);
			}

			#pragma endregion

			#pragma region Protected Methods

			/// <summary> 
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		private:
			void DisposeObject(bool disposing);

			#pragma endregion

			void chkUseDynamicVisibility_CheckedChanged(Object ^sender, EventArgs ^e);

			void btnGrabExtents_Click(Object ^sender, EventArgs ^e);




		};
	}
}
