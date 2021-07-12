#include "LayoutPropertyGrid.h"
#include "LayoutControl.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Layout::Elements;
using namespace System::ComponentModel;
namespace TopoGraphicxGIS
{
	namespace Layout
	{

		LayoutPropertyGrid::LayoutPropertyGrid()
		{
			InitializeComponent();
		}

		TopoGraphicxGIS::Layout::LayoutControl ^LayoutPropertyGrid::LayoutControl::get()
		{
			return _layoutControl;
		}

		void LayoutPropertyGrid::LayoutControl::set(TopoGraphicxGIS::Layout::LayoutControl ^value)
		{
			_layoutControl = value;
			if (_layoutControl == nullptr)
			{
				return;
			}
			_layoutControl->SelectionChanged += gcnew System::EventHandler(this, &LayoutPropertyGrid::LayoutControlSelectionChanged);
		}

		void LayoutPropertyGrid::LayoutControlSelectionChanged(Object ^sender, EventArgs ^e)
		{
			//This code is so that the property grid gets updates if one of the properties changes
			for each (LayoutElement ^selecteElement in _layoutControl->LayoutElements)
			{
				selecteElement->Invalidated -= gcnew System::EventHandler(this, &LayoutPropertyGrid::SelecteElementInvalidated);
			}
			for each (LayoutElement ^selecteElement in _layoutControl->SelectedLayoutElements)
			{
				selecteElement->Invalidated += gcnew System::EventHandler(this, &LayoutPropertyGrid::SelecteElementInvalidated);
			}


			//If there is no selection get the layoutControls properties otherwise show the selected elements properties
			if (_layoutControl->SelectedLayoutElements->Count > 0)
			{
				_propertyGrid->SelectedObjects = _layoutControl->SelectedLayoutElements->ToArray();
			}
			else
			{
				_propertyGrid->SelectedObjects = nullptr;
			}
		}

		void LayoutPropertyGrid::SelecteElementInvalidated(Object ^sender, EventArgs ^e)
		{
			//If there is no selection get the layoutControls properties otherwise show the selected elements properties
			_propertyGrid->Refresh();
		}

		void LayoutPropertyGrid::LayoutPropertyGrid_KeyUp(Object ^sender, KeyEventArgs ^e)
		{
			switch (e->KeyCode)
			{
				case Keys->Delete:
					_layoutControl->DeleteSelected();
					break;
				case Keys->F5:
					_layoutControl->RefreshElements();
					break;
				default:
					break;
			}
		}

		void LayoutPropertyGrid::InitializeComponent()
		{
			this->_propertyGrid = gcnew System::Windows::Forms::PropertyGrid();
			this->SuspendLayout();
			// 
			// propertyGrid1
			// 
			this->_propertyGrid->Dock = System::Windows::Forms::DockStyle::Fill;
			this->_propertyGrid->Location = gcnew System::Drawing::Point(0, 0);
			this->_propertyGrid->Name = "propertyGrid1";
			this->_propertyGrid->Size = gcnew System::Drawing::Size(150, 150);
			this->_propertyGrid->TabIndex = 0;
			// 
			// LayoutPropertyGrid
			// 
			this->Controls->Add(this->_propertyGrid);
			this->Name = "LayoutPropertyGrid";
			this->KeyUp += gcnew KeyEventHandler(this, &LayoutPropertyGrid::LayoutPropertyGrid_KeyUp);
			this->ResumeLayout(false);
		}
	}
}
