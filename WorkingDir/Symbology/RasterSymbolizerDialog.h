#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <any>
#include "tangible_event.h"

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The core libraries for the MapWindow 6.0 project.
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
// The Original Code is from MapWindow.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/24/2008 6:55:40 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace MapWindow::Components;
using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Main;

namespace MapWindow
{
	namespace Forms
	{
		/// <summary>
		/// A ColorBreakEditor form for rasters
		/// </summary>
		class RasterSymbolizerDialog : public System::Windows::Forms::Form
		{
	//		#region Private Variables

		private:
			IRasterSymbolizer *_rasterSymbolizer;
			IRasterSymbolizer *_backupCopy;

			/// <summary>
			/// Required designer variable.
			/// </summary>
			IContainer *components;

			// Designer Variables
			Button *btnOK;
			Button *btnApply;
			Panel *pnlHeader;
			Panel *pnlFooter;
			Button *btnCancel;
			Panel *pnlColorBreakEditor;
			ColorBreakViewer *csvEditor;
			ToolStrip *tsbMinus;
			ToolStripButton *tsbOpen;
			ToolStripButton *tsbSave;
			ToolStripButton *tsbAdd;
			ToolStripButton *tsbRemove;
			CheckBox *chkComputeHillshade;
			ToolStripSplitButton *tsbWizard;
			ToolStripMenuItem *mnuColorRamp;
			ToolStripMenuItem *mnuEqualBreaks;
			ToolStripMenuItem *mnuUniqueValues;
			ToolStripMenuItem *mnuPredefined;
			ComboBox *cmbGradientStyle;
			Label *lblGradient;
			Button *btnClassify;
			ComboBox *cmbNumberFormat;
			Button *btnShadedRelief;
			ToolStripMenuItem *mnuDeadSea;
			ToolStripMenuItem *mnuDesert;
			ToolStripMenuItem *mnuFallLeaves;
			ToolStripMenuItem *mnuGlaciers;
			ToolStripMenuItem *mnuHighway;
			ToolStripMenuItem *mnuMeadow;
			ToolStripMenuItem *mnuSummerMountains;
			ToolStripMenuItem *mnuValleyFires;
			Label *lblDecimalCount;
			TextBox *txtDecimalCount;
			ToolTip *ttInfo;
			mwStatusStrip *mwStatusStrip1;
			ToolStripStatusLabel *statusText;
			ToolStripProgressBar *statusProgressBar;
			TextBox *txtOpacity;
			Label *lblOpacity;
			CheckBox *chkDrapeLayers;
			CheckBox *chkSmooth;
			Label *lblNumberFormat;

	//		#endregion

	//		#region Constructors

			/// <summary>
			/// Creates a new ColorbreakEditor form
			/// </summary>
		public:
			virtual ~RasterSymbolizerDialog()
			{
				this->Dispose(true);

				delete _rasterSymbolizer;
				delete _backupCopy;
				delete components;
				delete btnOK;
				delete btnApply;
				delete pnlHeader;
				delete pnlFooter;
				delete btnCancel;
				delete pnlColorBreakEditor;
				delete csvEditor;
				delete tsbMinus;
				delete tsbOpen;
				delete tsbSave;
				delete tsbAdd;
				delete tsbRemove;
				delete chkComputeHillshade;
				delete tsbWizard;
				delete mnuColorRamp;
				delete mnuEqualBreaks;
				delete mnuUniqueValues;
				delete mnuPredefined;
				delete cmbGradientStyle;
				delete lblGradient;
				delete btnClassify;
				delete cmbNumberFormat;
				delete btnShadedRelief;
				delete mnuDeadSea;
				delete mnuDesert;
				delete mnuFallLeaves;
				delete mnuGlaciers;
				delete mnuHighway;
				delete mnuMeadow;
				delete mnuSummerMountains;
				delete mnuValleyFires;
				delete lblDecimalCount;
				delete txtDecimalCount;
				delete ttInfo;
				delete mwStatusStrip1;
				delete statusText;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
