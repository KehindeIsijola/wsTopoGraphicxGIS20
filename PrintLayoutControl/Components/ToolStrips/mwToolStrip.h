#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class IBasicMap; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 11/8/2008 2:13:10 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Drawing;

namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// mwToolBar
		/// </summary>
		public ref class mwToolStrip : ToolStrip
		{

			#pragma region Events

			/// <summary>
			/// Occurs when the print button is clicked
			/// </summary>
		public:
			event EventHandler ^PrintClicked;

			#pragma endregion

			#pragma region Private Variables

		private:
			ToolStripButton ^cmdNew;
			ToolStripButton ^cmdOpen;
			ToolStripButton ^cmdSave;
			ToolStripButton ^cmdPrint;
			ToolStripButton ^cmdAddData;
			ToolStripButton ^cmdPan;
			ToolStripButton ^cmdSelect;
			ToolStripButton ^cmdZoom;
			ToolStripButton ^cmdInfo;
			ToolStripButton ^cmdTable;
			System::ComponentModel::IContainer ^components;
			ToolStripButton ^cmdMaxExtents;
			ToolStripButton ^cmdLabel;
			IBasicMap ^_basicMap;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of mwToolBar
			/// </summary>
		public:
			mwToolStrip();

			/// <summary>
			/// Constructs and initializes this toolbar using the specified IBasicMap
			/// </summary>
			/// <param name="map">The map for the toolbar to interact with</param>
			mwToolStrip(IBasicMap ^map);


		private:
			void Configure();



			#pragma endregion

			#pragma region Windows Form Designer generated code

			/// <summary>
			/// Warning: Using the normal resource manager that is used by default by the program will cause
			/// the entire application to crash in mono.
			/// </summary>
			void InitializeComponent();


			#pragma endregion

			void cmdLabel_Click(Object ^sender, EventArgs ^e);

			void cmdMaxExtents_Click(Object ^sender, EventArgs ^e);

			void cmdTable_Click(Object ^sender, EventArgs ^e);

			void cmdInfo_Click(Object ^sender, EventArgs ^e);

			void cmdZoom_Click(Object ^sender, EventArgs ^e);

			void cmdSelect_Click(Object ^sender, EventArgs ^e);

			void cmdPan_Click(Object ^sender, EventArgs ^e);

			void cmdAddData_Click(Object ^sender, EventArgs ^e);

			void cmdPrint_Click(Object ^sender, EventArgs ^e);

			/// <summary>
			/// Fires the PrintClicked event
			/// </summary>
		protected:
			virtual void OnPrintClicked();

		private:
			void cmdSave_Click(Object ^sender, EventArgs ^e);

			void cmdOpen_Click(Object ^sender, EventArgs ^e);

			void cmdNew_Click(Object ^sender, EventArgs ^e);

			#pragma region Methods

			/// <summary>
			/// Initializes the map tool, telling it what map that it will be working with.
			/// </summary>
			/// <param name="map">Any implementation of IBasicMap that the tool can work with</param>
		public:
			virtual void Init(IBasicMap ^map);


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the basic map that this toolbar will interact with by default
			/// </summary>
			property IBasicMap ^Map
			{
				virtual IBasicMap ^get();
				virtual void set(IBasicMap ^value);
			}

			#pragma endregion


		};
	}
}
