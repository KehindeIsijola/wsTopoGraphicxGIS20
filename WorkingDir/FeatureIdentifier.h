#pragma once

#include <string>
#include <unordered_map>
#include <vector>
#include <any>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Forms { class ListBoxDialog; } }

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The core assembly for the MapWindow 6.0 distribution.
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specific language governing rights and 
// limitations under the License. 
//
// The Original Code is MapWindow.dll
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/2/2009 12:28:53 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Components;
using namespace MapWindow::Geometries;

namespace MapWindow
{
	namespace Forms
	{
		/// <summary>
		/// FeatureIdentifier
		/// </summary>
		class FeatureIdentifier : public System::Windows::Forms::Form
		{
		private:
			SplitContainer *splitContainer1;
			TreeView *treFeatures;
			DataGridView *dgvAttributes;
			std::wstring _previouslySelectedLayerName;
			ContextMenu *mnuTreeContext;
			std::unordered_map<std::wstring, std::wstring> _featureIDFields;
			MenuItem *_mnuSelectMenu;
			MenuItem *_mnuAssignIdField;
			ListBoxDialog *_lstBox = new ListBoxDialog();
			IEnvelope *_activeRegion;

	//		#region Private Variables

			/// <summary>
			/// Required designer variable.
			/// </summary>
			System::ComponentModel::IContainer *components = nullptr;



	//		#endregion


	//		#region Windows Form Designer generated code

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
		public:
			virtual ~FeatureIdentifier()
			{
				this->Dispose(true);

				delete splitContainer1;
				delete treFeatures;
				delete dgvAttributes;
				delete mnuTreeContext;
				delete _mnuSelectMenu;
				delete _mnuAssignIdField;
				delete _lstBox;
				delete _activeRegion;
				delete components;
			}

		private:
			void InitializeComponent();

	//		#endregion

	//		#region Constructors

			/// <summary>
			/// Creates a new instance of FeatureIdentifier
			/// </summary>
		public:
			FeatureIdentifier();

		private:
			void _mnuAssignIdField_Click(std::any sender, EventArgs *e);

			void selectMenu_Click(std::any sender, EventArgs *e);

			void treFeatures_MouseUp(std::any sender, MouseEventArgs *e);

	//		#endregion

	//		#region Methods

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
			virtual void Add(IFeatureLayer *layer, IEnvelope *bounds);

			/// <summary>
			/// Re-selects the same layer that was being investigated before.
			/// </summary>
			virtual void ReSelect();


	//		#endregion

	//		#region Properties

	//		#endregion

	//		#region Events

	//		#endregion

	//		#region Event Handlers

	//		#endregion

	//		#region Private Functions

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		private:
			void Dispose(bool disposing);

	//		#endregion

			void treFeatures_AfterSelect(std::any sender, TreeViewEventArgs *e);

			/// <summary>
			/// Overrides the normal closing behavior to prevent accidentally referencing a
			/// disposed form later.  This also allows the form to display slightly faster
			/// after the first time.
			/// </summary>
			/// <param name="e"></param>
		protected:
			void OnClosing(CancelEventArgs *e) override;


		};
	}
}
