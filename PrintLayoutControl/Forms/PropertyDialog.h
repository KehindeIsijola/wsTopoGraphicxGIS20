#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The core libraries for the TopoGraphicxGIS 6.0 project.
//
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is TopoGraphicxGIS.dll
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in Fall 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace System::Windows::Forms::Design;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Forms
	{


		/// <summary>
		/// A Dialog that can be useful for showing properties
		/// </summary>
		public ref class PropertyDialog : System::Windows::Forms::Form
		{

			#pragma region Private Variables


		private:
			IWindowsFormsEditorService ^_dialogProvider;

			// Designer variables
			System::Windows::Forms::PropertyGrid ^propertyGrid1;
			System::Windows::Forms::Button ^cmdOK;
			System::Windows::Forms::Button ^cmdCancel;
			System::Windows::Forms::Button ^cmdApply;


			/// <summary>
			/// Required designer variable.
			/// </summary>
			System::ComponentModel::IContainer ^components = nullptr;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// This creates a new instance of the Dialog
			/// </summary>
		public:
			virtual ~PropertyDialog()
			{
				this->DisposeObject(true);
			}

		private protected:
			!PropertyDialog()
			{
				this->DisposeObject(false);
			}

		public:
			PropertyDialog();

			/// <summary>
			/// This creates a new instance of the Dialog
			/// </summary>
			/// <param name="dialogProvider">A Dialog provider... this doesn't seem to do anything yet</param>
			PropertyDialog(IWindowsFormsEditorService ^dialogProvider);





			#pragma endregion

			#pragma region Windows Form Designer generated code

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
		private:
			void InitializeComponent();

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// This provides access to the property grid on this dialog
			/// </summary>
		public:
			property PropertyGrid ^PropertyGrid
			{
				PropertyGrid ^get();
				void set(PropertyGrid ^value);
			}

			#pragma endregion

			#pragma region Events

			/// <summary>
			/// This event occurs when someone presses the apply button
			/// </summary>
			virtual event EventHandler ^ChangesApplied;

			/// <summary>
			/// Fires the ChangesApplied event
			/// </summary>
		protected:
			virtual void OnChangesApplied();

			#pragma endregion

			#pragma region EventHandlers


		private:
			void cmdApply_click(Object ^sender, EventArgs ^e);

			void cmdOK_click(Object ^sender, EventArgs ^e);

			void cmdCancel_click(Object ^sender, EventArgs ^e);

			#pragma endregion

			#pragma region Private Functions

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			void DisposeObject(bool disposing);

			#pragma endregion

		};
	}
}
