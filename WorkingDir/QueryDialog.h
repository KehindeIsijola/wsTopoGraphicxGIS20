#pragma once

#include <string>
#include <any>
#include "tangible_event.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/30/2009 11:29:27 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//Kandasamy Prasanna: contribute to modify the Execute Button in 09/17/2009
//
//********************************************************************************************************
using namespace MapWindow::Components;

namespace MapWindow
{
	namespace Forms
	{
		/// <summary>
		/// This will load to get query from user
		/// </summary>
		class QueryDialog : public System::Windows::Forms::Form
		{
	//	   #region Events

			/// <summary>
			/// Occurs whenever the apply changes button is clicked, or else when the ok button is clicked.
			/// </summary>
		public:
			TangibleEvent<EventHandler> *ChangesApplied = new TangibleEvent<EventHandler>();

	//		#endregion

		private:
			Panel *panel1;
			Button *btnCancel;
			SQLQueryControl *sqlQueryControl1;
			Button *btnExecute;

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
			virtual ~QueryDialog()
			{
				this->Dispose(true);

				delete panel1;
				delete btnCancel;
				delete sqlQueryControl1;
				delete btnExecute;
				delete components;
			}

		private:
			void InitializeComponent();

	//		#endregion

	//		#region Constructors

			/// <summary>
			/// Creates a new instance of CollectionPropertyGrid
			/// </summary>
		public:
			QueryDialog();

	//		#endregion

	//		#region Methods

	//		#endregion

	//		#region Properties

			/// <summary>
			/// Gets or sets the string expression.  Setting this will set the initial
			/// text content in the dialog.
			/// </summary>
			std::wstring getExpression() const;
			void setExpression(const std::wstring &value);

			/// <summary>
			/// Gets or sets the DataTable that hte expression dialog uses.
			/// </summary>
			DataTable *getTable() const;
			void setTable(DataTable *value);

	//		#endregion

	//		#region Events

	//		#endregion

	//		#region Event Handlers


		private:
			void btnCancel_Click(std::any sender, EventArgs *e);

			void btnExecute_Click(std::any sender, EventArgs *e);


	//		#endregion

	//		#region Protected Methods

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			void Dispose(bool disposing);

			/// <summary>
			/// Fires the ChangesApplied event
			/// </summary>
		protected:
			virtual void OnApplyChanges();

	//		#endregion



		};
	}
}
