#include "DynamicVisibilityControl.h"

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

		DynamicVisibilityControl::DynamicVisibilityControl()
		{
			InitializeComponent();
		}

		DynamicVisibilityControl::DynamicVisibilityControl(IWindowsFormsEditorService ^dialogProvider, ILayer ^layer)
		{
			_dialogProvider = dialogProvider;
			_useDynamicVisibility = layer->UseDynamicVisibility;
			_dynamicVisibilityWidth = layer->DynamicVisibilityWidth;
			_layer = layer;
			InitializeComponent();
		}

		void DynamicVisibilityControl::InitializeComponent()
		{
			this->chkUseDynamicVisibility = gcnew System::Windows::Forms::CheckBox();
			this->btnGrabExtents = gcnew System::Windows::Forms::Button();
			this->SuspendLayout();
			// 
			// chkUseDynamicVisibility
			// 
			this->chkUseDynamicVisibility->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->chkUseDynamicVisibility->CheckAlign = System::Drawing::ContentAlignment::MiddleRight;
			this->chkUseDynamicVisibility->Location = gcnew System::Drawing::Point(0, 0);
			this->chkUseDynamicVisibility->Name = "chkUseDynamicVisibility";
			this->chkUseDynamicVisibility->Size = gcnew System::Drawing::Size(148, 34);
			this->chkUseDynamicVisibility->TabIndex = 0;
			this->chkUseDynamicVisibility->Text = "Use &Dynamic Visibility";
			this->chkUseDynamicVisibility->UseVisualStyleBackColor = true;
			this->chkUseDynamicVisibility->CheckedChanged += gcnew System::EventHandler(this, &DynamicVisibilityControl::chkUseDynamicVisibility_CheckedChanged);
			// 
			// btnGrabExtents
			// 
			this->btnGrabExtents->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->btnGrabExtents->Location = gcnew System::Drawing::Point(8, 60);
			this->btnGrabExtents->Name = "btnGrabExtents";
			this->btnGrabExtents->Size = gcnew System::Drawing::Size(132, 23);
			this->btnGrabExtents->TabIndex = 1;
			this->btnGrabExtents->Text = "&Use Current Extents";
			this->btnGrabExtents->UseVisualStyleBackColor = true;
			this->btnGrabExtents->Click += gcnew System::EventHandler(this, &DynamicVisibilityControl::btnGrabExtents_Click);
			// 
			// DynamicVisibilityControl
			// 
			this->BackColor = System::Drawing::SystemColors::Control;
			this->Controls->Add(this->btnGrabExtents);
			this->Controls->Add(this->chkUseDynamicVisibility);
			this->Name = "DynamicVisibilityControl";
			this->Size = gcnew System::Drawing::Size(148, 92);
			this->ResumeLayout(false);

		}

		double DynamicVisibilityControl::DynamicVisibilityWidth::get()
		{
			return _dynamicVisibilityWidth;
		}

		void DynamicVisibilityControl::DynamicVisibilityWidth::set(double value)
		{
			_dynamicVisibilityWidth = value;
		}

		IEnvelope ^DynamicVisibilityControl::GrabExtents::get()
		{
			return _grabExtents;
		}

		void DynamicVisibilityControl::GrabExtents::set(IEnvelope ^value)
		{
			_grabExtents = value;
		}

		bool DynamicVisibilityControl::UseDynamicVisibility::get()
		{
			return _useDynamicVisibility;
		}

		void DynamicVisibilityControl::UseDynamicVisibility::set(bool value)
		{
			_useDynamicVisibility = value;
		}

		void DynamicVisibilityControl::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void DynamicVisibilityControl::chkUseDynamicVisibility_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			_useDynamicVisibility = chkUseDynamicVisibility->Checked;
			if (_layer != nullptr)
			{
				_layer->UseDynamicVisibility = chkUseDynamicVisibility->Checked;
			}
		}

		void DynamicVisibilityControl::btnGrabExtents_Click(Object ^sender, EventArgs ^e)
		{
			if (_layer != nullptr)
			{

				_dynamicVisibilityWidth = _layer->MapFrame.Extents->Width;
				_layer->DynamicVisibilityWidth = _dynamicVisibilityWidth;
				_layer->UseDynamicVisibility = true;
			}
			else
			{
				_dynamicVisibilityWidth = _grabExtents->Width;
			}
			if (_dialogProvider != nullptr)
			{
				_dialogProvider->CloseDropDown();
			}
			this->Hide();
		}
	}
}
