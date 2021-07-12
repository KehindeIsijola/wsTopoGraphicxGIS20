#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Forms { ref class ListBoxDialog; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The core assembly for the TopoGraphicxGIS 6.0 distribution.
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specific language governing rights and 
// limitations under the License. 
//
// The Original Code is TopoGraphicxGIS.dll
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/2/2009 12:28:53 PM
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
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Forms
	{
		/// <summary>
		/// FeatureIdentifier
		/// </summary>
		public ref class FeatureIdentifier : System::Windows::Forms::Form
		{
		private:
			SplitContainer ^splitContainer1;
			TreeView ^treFeatures;
			DataGridView ^dgvAttributes;
			String ^_previouslySelectedLayerName;
			ContextMenu ^mnuTreeContext;
			Dictionary<String^, String^> ^_featureIDFields;
			MenuItem ^_mnuSelectMenu;
			MenuItem ^_mnuAssignIdField;
			ListBoxDialog ^_lstBox = gcnew ListBoxDialog();
			IEnvelope ^_activeRegion;

			#pragma region Private Variables

			/// <summary>
			/// Required designer variable.
			/// </summary>
			System::ComponentModel::IContainer ^components = nullptr;



			#pragma endregion


			#pragma region Windows Form Designer generated code

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
		public:
			virtual ~FeatureIdentifier()
			{
				this->DisposeObject(true);
			}

		private protected:
			!FeatureIdentifier()
			{
				this->DisposeObject(false);
			}

		private:
			void InitializeComponent();

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of FeatureIdentifier
			/// </summary>
		public:
			FeatureIdentifier();

		private:
			void _mnuAssignIdField_Click(Object ^sender, EventArgs ^e);

			void selectMenu_Click(Object ^sender, EventArgs ^e);

			void treFeatures_MouseUp(Object ^sender, MouseEventArgs ^e);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Clears the items in the tree
			/// </summary>
		public:
			virtual void Clear();

			/// <summary>
			/// Adds a new node to the tree view with the layer name
			/// </summary>
			/// <param name="layer"></param>
			/// <param name="bounds"></param>
			virtual void Add(IFeatureLayer ^layer, IEnvelope ^bounds);

			/// <summary>
			/// Re-selects the same layer that was being investigated before.
			/// </summary>
			virtual void ReSelect();


			#pragma endregion

			#pragma region Properties

			#pragma endregion

			#pragma region Events

			#pragma endregion

			#pragma region Event Handlers

			#pragma endregion

			#pragma region Private Functions

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		private:
			void DisposeObject(bool disposing);

			#pragma endregion

			void treFeatures_AfterSelect(Object ^sender, TreeViewEventArgs ^e);

			/// <summary>
			/// Overrides the normal closing behavior to prevent accidentally referencing a
			/// disposed form later.  This also allows the form to display slightly faster
			/// after the first time.
			/// </summary>
			/// <param name="e"></param>
		protected:
			virtual void OnClosing(CancelEventArgs ^e) override;


		};
	}
}
