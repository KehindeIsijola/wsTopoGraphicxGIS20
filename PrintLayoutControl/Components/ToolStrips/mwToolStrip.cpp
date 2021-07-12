#include "mwToolStrip.h"
#include "../IBasicMap.h"
#include "../ToolModes.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		mwToolStrip::mwToolStrip()
		{
			InitializeComponent();

		}

		mwToolStrip::mwToolStrip(IBasicMap ^map)
		{
			Init(map);
			InitializeComponent();
		}

		void mwToolStrip::Configure()
		{


		}

		void mwToolStrip::InitializeComponent()
		{
			this->components = gcnew System::ComponentModel::Container();
			this->cmdNew = gcnew System::Windows::Forms::ToolStripButton();
			this->cmdOpen = gcnew System::Windows::Forms::ToolStripButton();
			this->cmdSave = gcnew System::Windows::Forms::ToolStripButton();
			this->cmdPrint = gcnew System::Windows::Forms::ToolStripButton();
			this->cmdAddData = gcnew System::Windows::Forms::ToolStripButton();
			this->cmdPan = gcnew System::Windows::Forms::ToolStripButton();
			this->cmdSelect = gcnew System::Windows::Forms::ToolStripButton();
			this->cmdZoom = gcnew System::Windows::Forms::ToolStripButton();
			this->cmdInfo = gcnew System::Windows::Forms::ToolStripButton();
			this->cmdTable = gcnew System::Windows::Forms::ToolStripButton();
			this->cmdMaxExtents = gcnew System::Windows::Forms::ToolStripButton();
			this->cmdLabel = gcnew System::Windows::Forms::ToolStripButton();
			this->SuspendLayout();
			// 
			// cmdNew
			// 
			this->cmdNew->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->cmdNew->Image = Images::file_new;
			this->cmdNew->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->cmdNew->Name = "cmdNew";
			this->cmdNew->Size = gcnew System::Drawing::Size(23, 69);
			this->cmdNew->ToolTipText = "New";
			this->cmdNew->Click += gcnew System::EventHandler(this, &mwToolStrip::cmdNew_Click);
			// 
			// cmdOpen
			// 
			this->cmdOpen->Image = Images::FolderOpen;
			this->cmdOpen->Name = "cmdOpen";
			this->cmdOpen->Size = gcnew System::Drawing::Size(23, 69);
			this->cmdOpen->ToolTipText = "Open Project";
			this->cmdOpen->Click += gcnew System::EventHandler(this, &mwToolStrip::cmdOpen_Click);
			// 
			// cmdSave
			// 
			this->cmdSave->Image = Images::file_saveas;
			this->cmdSave->Name = "cmdSave";
			this->cmdSave->Size = gcnew System::Drawing::Size(23, 69);
			this->cmdSave->ToolTipText = "Save Project";
			this->cmdSave->Click += gcnew System::EventHandler(this, &mwToolStrip::cmdSave_Click);
			// 
			// cmdPrint
			// 
			this->cmdPrint->Image = Images::printer;
			this->cmdPrint->Name = "cmdPrint";
			this->cmdPrint->Size = gcnew System::Drawing::Size(23, 20);
			this->cmdPrint->ToolTipText = "Print";
			this->cmdPrint->Click += gcnew System::EventHandler(this, &mwToolStrip::cmdPrint_Click);
			// 
			// cmdAddData
			//
			this->cmdAddData->Image = Images::mnuLayerAdd;
			this->cmdAddData->Name = "cmdAddData";
			this->cmdAddData->Size = gcnew System::Drawing::Size(23, 20);
			this->cmdAddData->ToolTipText = "Add Data";
			this->cmdAddData->Click += gcnew System::EventHandler(this, &mwToolStrip::cmdAddData_Click);
			// 
			// cmdPan
			// 
			this->cmdPan->Image = Images::Pan::ToBitmap();
			this->cmdPan->Name = "cmdPan";
			this->cmdPan->Size = gcnew System::Drawing::Size(23, 20);
			this->cmdPan->ToolTipText = "Pan";
			this->cmdPan->Click += gcnew System::EventHandler(this, &mwToolStrip::cmdPan_Click);
			// 
			// cmdSelect
			// 
			this->cmdSelect->Image = Images::select::ToBitmap();
			this->cmdSelect->Name = "cmdSelect";
			this->cmdSelect->Size = gcnew System::Drawing::Size(23, 20);
			this->cmdSelect->ToolTipText = "Select";
			this->cmdSelect->Click += gcnew System::EventHandler(this, &mwToolStrip::cmdSelect_Click);
			// 
			// cmdZoom
			//
			this->cmdZoom->Image = Images::zoom_in::ToBitmap();
			this->cmdZoom->Name = "cmdZoom";
			this->cmdZoom->Size = gcnew System::Drawing::Size(23, 20);
			this->cmdZoom->ToolTipText = "Zoom";
			this->cmdZoom->Click += gcnew System::EventHandler(this, &mwToolStrip::cmdZoom_Click);
			// 
			// cmdInfo
			// 
			this->cmdInfo->Image = Images::info;
			this->cmdInfo->Name = "cmdInfo";
			this->cmdInfo->Size = gcnew System::Drawing::Size(23, 20);
			this->cmdInfo->ToolTipText = "Identifier";
			this->cmdInfo->Click += gcnew System::EventHandler(this, &mwToolStrip::cmdInfo_Click);
			// 
			// cmdTable
			// 
			this->cmdTable->Image = Images::table;
			this->cmdTable->Name = "cmdTable";
			this->cmdTable->Size = gcnew System::Drawing::Size(23, 20);
			this->cmdTable->ToolTipText = "Attributes";
			this->cmdTable->Click += gcnew System::EventHandler(this, &mwToolStrip::cmdTable_Click);
			// 
			// cmdMaxExtents
			// 
			this->cmdMaxExtents->Image = Images::zoom_full_extent::ToBitmap();
			this->cmdMaxExtents->Name = "cmdMaxExtents";
			this->cmdMaxExtents->Size = gcnew System::Drawing::Size(23, 20);
			this->cmdMaxExtents->ToolTipText = "Zoom to Maximum Extents";
			this->cmdMaxExtents->Click += gcnew System::EventHandler(this, &mwToolStrip::cmdMaxExtents_Click);

			// 
			// cmdLabel
			// 
			this->cmdLabel->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->cmdLabel->Image = Images::Label;
			this->cmdLabel->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->cmdLabel->Name = "cmdLabel";
			this->cmdLabel->Size = gcnew System::Drawing::Size(23, 23);
			this->cmdLabel->Click += gcnew EventHandler(this, &mwToolStrip::cmdLabel_Click);
			// 
			// mwToolStrip
			// 
			this->Items->AddRange(gcnew array<System::Windows::Forms::ToolStripItem^>(12) {this->cmdNew, this->cmdOpen, this->cmdSave, this->cmdPrint, this->cmdAddData, this->cmdPan, this->cmdSelect, this->cmdZoom, this->cmdInfo, this->cmdTable, this->cmdMaxExtents, this->cmdLabel});
			this->Size = gcnew System::Drawing::Size(100, 72);
			this->ResumeLayout(false);

		}

		void mwToolStrip::cmdLabel_Click(Object ^sender, EventArgs ^e)
		{
			if (_basicMap == nullptr)
			{
				return;
			}
			_basicMap->CursorMode = ToolModes::Label;
		}

		void mwToolStrip::cmdMaxExtents_Click(Object ^sender, EventArgs ^e)
		{
			if (_basicMap == nullptr)
			{
				return;
			}
			_basicMap->ZoomToMaxExtent();
		}

		void mwToolStrip::cmdTable_Click(Object ^sender, EventArgs ^e)
		{
			if (_basicMap == nullptr)
			{
				return;
			}
			for each (ILayer ^layer in _basicMap->MapFrame->Layers)
			{
				IFeatureLayer ^fl = dynamic_cast<IFeatureLayer^>(layer);
				if (fl == nullptr)
				{
					continue;
				}
				if (fl->IsSelected == false)
				{
					continue;
				}
				fl->ShowAttributes();
			}
		}

		void mwToolStrip::cmdInfo_Click(Object ^sender, EventArgs ^e)
		{
			if (_basicMap == nullptr)
			{
				return;
			}
			_basicMap->CursorMode = ToolModes::Info;
		}

		void mwToolStrip::cmdZoom_Click(Object ^sender, EventArgs ^e)
		{
			if (_basicMap == nullptr)
			{
				return;
			}
			_basicMap->CursorMode = ToolModes::Zoom;
		}

		void mwToolStrip::cmdSelect_Click(Object ^sender, EventArgs ^e)
		{
			if (_basicMap == nullptr)
			{
				return;
			}
			_basicMap->CursorMode = ToolModes::Select;
		}

		void mwToolStrip::cmdPan_Click(Object ^sender, EventArgs ^e)
		{
			if (_basicMap == nullptr)
			{
				return;
			}
			_basicMap->CursorMode = ToolModes::Pan;
		}

		void mwToolStrip::cmdAddData_Click(Object ^sender, EventArgs ^e)
		{
			if (_basicMap == nullptr)
			{
				return;
			}
			_basicMap->OpenLayer();
		}

		void mwToolStrip::cmdPrint_Click(Object ^sender, EventArgs ^e)
		{
			OnPrintClicked();
		}

		void mwToolStrip::OnPrintClicked()
		{
			PrintClicked(this, gcnew EventArgs());
		}

		void mwToolStrip::cmdSave_Click(Object ^sender, EventArgs ^e)
		{
			throw gcnew NotImplementedException();
		}

		void mwToolStrip::cmdOpen_Click(Object ^sender, EventArgs ^e)
		{
			throw gcnew NotImplementedException();
		}

		void mwToolStrip::cmdNew_Click(Object ^sender, EventArgs ^e)
		{
			throw gcnew NotImplementedException();
		}

		void mwToolStrip::Init(IBasicMap ^map)
		{
			_basicMap = map;
		}

		IBasicMap ^mwToolStrip::Map::get()
		{
			return _basicMap;
		}

		void mwToolStrip::Map::set(IBasicMap ^value)
		{
			_basicMap = value;
		}
	}
}
