#include "TopoGraphicxGIS.Components.ColorBreakPanel.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace System::ComponentModel;
using namespace System::Collections::Generic;
using namespace System::Diagnostics;
using namespace System::Text;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		ColorBreakPanel::ColorBreakPanel()
		{
			Panel::AutoSize = false;
			ttHelp = gcnew ToolTip();
			_highlightBrush = gcnew SolidBrush(_highlightColor);
			_highlightTextBrush = gcnew SolidBrush(_highlightTextColor);
			_errorBrush = gcnew SolidBrush(_errorColor);
			_backBrush = gcnew SolidBrush(BackColor);
			_foreBrush = gcnew SolidBrush(ForeColor);
			_colorBreaks = gcnew List<IColorCategory^>();
			txtEditBox = gcnew TextBox();
			txtEditBox->Validating += gcnew CancelEventHandler(this, &ColorBreakPanel::txtEditBox_Validating);
			txtEditBox->TextChanged += gcnew EventHandler(this, &ColorBreakPanel::txtEditBox_TextChanged);
			txtEditBox->Parent = this;
			txtEditBox->Visible = false;
			this->MouseDown += gcnew MouseEventHandler(this, &ColorBreakPanel::ColorBreakPanel_MouseDown);
			this->MouseMove += gcnew MouseEventHandler(this, &ColorBreakPanel::ColorBreakPanel_MouseMove);
			this->MouseLeave += gcnew EventHandler(this, &ColorBreakPanel::ColorBreakPanel_MouseLeave);
			tmrTip = gcnew Timer();
			tmrTip->Tick += gcnew EventHandler(this, &ColorBreakPanel::tmrTip_Tick);
			_lastIndexTipShown = true;

		}

		void ColorBreakPanel::ColorBreakPanel_MouseLeave(Object ^sender, EventArgs ^e)
		{
			tmrTip->Stop();
			_lastIndexTipShown = true;
			ttHelp->Hide(this);
		}

		void ColorBreakPanel::tmrTip_Tick(Object ^sender, EventArgs ^e)
		{
			if (_lastMousePosition == _lastTickPosition)
			{
				if (_lastMouseIndex != -1)
				{
					if (_contentStyle == ColorPanelStyle::Values)
					{
						ttHelp->Show(_colorBreaks[_lastMouseIndex]->Status, this, _lastMousePosition->X, _lastMousePosition->Y + 20);
					}
					else if (_contentStyle == ColorPanelStyle::Captions)
					{
						ttHelp->Show(MessageStrings::ColorBreakCaptionHelp, this, _lastMousePosition->X, _lastMousePosition->Y + 20);
					}
					else
					{
						ttHelp->Show(MessageStrings::ColorBreakColorHelp, this, _lastMousePosition->X, _lastMousePosition->Y + 20);
					}
						_lastIndexTipShown = true;
					tmrTip->Stop();
					return;
				}
			}
			_lastTickPosition = _lastMousePosition;

		}

		void ColorBreakPanel::ColorBreakPanel_MouseMove(Object ^sender, MouseEventArgs ^e)
		{

			int index = GetIndexAt(e->Y);
			if (index != _lastMouseIndex)
			{
				if (_lastIndexTipShown == true)
				{
					tmrTip->Start();
				}
				_lastIndexTipShown = false;
				_lastMouseIndex = index;
				_lastMousePosition = e->Location;
				return;
			}
			if (e->Location != _lastMousePosition)
			{
				ttHelp->Hide(this);
				_lastMousePosition = e->Location;
			}



		}

		void ColorBreakPanel::ShowTip()
		{

		}

		bool ColorBreakPanel::HasErrors::get()
		{
			return _hasErrors;
		}

		void ColorBreakPanel::HasErrors::set(bool value)
		{
			_hasErrors = value;
		}

		void ColorBreakPanel::OnKeyDown(KeyEventArgs ^e)
		{
			if (e->KeyData == Keys->Delete)
			{
				for (int index = _colorBreaks->Count - 1; index >= 0; index--)
				{
					if (_colorBreaks[index]->IsSelected)
					{
						_colorBreaks->RemoveAt(index);
					}
				}
				OnDataChanged();
				OnRefresh();
			}

		}

		void ColorBreakPanel::txtEditBox_TextChanged(Object ^sender, EventArgs ^e)
		{
			_textBoxEdited = true;
			if (_contentStyle == ColorPanelStyle::Values && _layerType == LayerTypes::Raster)
			{
				CheckNumericValues();
				UpdateStatus();
			}
		}

		void ColorBreakPanel::OnStatusUpdate()
		{
			StatusUpdated(this, gcnew EventArgs());
		}

		void ColorBreakPanel::UpdateStatus()
		{


			// Don't worry about errors in the other panels
			if (_contentStyle != ColorPanelStyle::Values)
			{
				return;
			}

			if (txtEditBox->Focused)
			{
				// The panel being 
				if (_hasEditError)
				{
					if (_hasErrors == false)
					{
						_hasErrors = true;

						OnStatusUpdate();
					}
					return;
				}

			}


			if (_hasErrors)
			{
				_hasErrors = false;
				OnStatusUpdate();

			}


		}

		void ColorBreakPanel::CheckNumericValues()
		{
			String ^val1, ^val2;
			if (_editIndex == -1)
			{
				return;
			}
			IColorCategory ^brk = _colorBreaks[_editIndex];


			if (txtEditBox->Text->Length == 0)
			{
				brk->Status = MessageStrings::ColorBreakValue;
				txtEditBox->BackColor = Color::White;
				_hasEditError = false;
				UpdateStatus();
				return;
			}

			int i = txtEditBox->Text->IndexOf(" - ");
			int j = txtEditBox->Text->IndexOf("-", 1);

			if (i > 0)
			{

				val1 = txtEditBox->Text->Substring(0, i)->Trim();
				val2 = txtEditBox->Text->Substring(i + 3)->Trim();
				if (Global::IsDouble(val1) == false || Global::IsDouble(val2) == false)
				{
					brk->Status = MessageStrings::ColorBreakNotNumeric;
					txtEditBox->BackColor = _errorColor;
					ttHelp->SetToolTip(txtEditBox, MessageStrings::ColorBreakNotNumeric);
					_hasEditError = true;
					UpdateStatus();
					return;
				}
				brk->Status = MessageStrings::ColorBreakValue;
				txtEditBox->BackColor = Color::White;
				_hasEditError = false;
				UpdateStatus();

			}
			if (j > 0)
			{
				val1 = txtEditBox->Text->Substring(0, j)->Trim();
				val2 = txtEditBox->Text->Substring(j + 1)->Trim();
				if (Global::IsDouble(val1) == false || Global::IsDouble(val2) == false)
				{
					brk->Status = MessageStrings::ColorBreakNotNumeric;
					txtEditBox->BackColor = _errorColor;
					ttHelp->SetToolTip(txtEditBox, MessageStrings::ColorBreakNotNumeric);
					_hasEditError = true;
					UpdateStatus();
					return;
				}
				brk->Status = MessageStrings::ColorBreakValue;
				txtEditBox->BackColor = Color::White;
				_hasEditError = false;
				UpdateStatus();


			}
			else
			{
				if (Global::IsDouble(txtEditBox->Text->Trim()))
				{
					brk->Status = MessageStrings::ColorBreakValue;
					txtEditBox->BackColor = Color::White;
					_hasEditError = false;
					UpdateStatus();
				}
				else
				{
					brk->Status = MessageStrings::ColorBreakNotNumeric;
					txtEditBox->BackColor = _errorColor;
					ttHelp->SetToolTip(txtEditBox, MessageStrings::ColorBreakNotNumeric);
					_hasEditError = true;
					UpdateStatus();
					return;
				}
			}


		}

		void ColorBreakPanel::txtEditBox_Validating(Object ^sender, CancelEventArgs ^e)
		{
			ValidateTextbox();
		}

		void ColorBreakPanel::ValidateTextbox()
		{
			if (_textBoxEdited == true)
			{
				UpdateValues();
			}
		}

		void ColorBreakPanel::ClearSelection()
		{
			OnClearSelection();
		}

		void ColorBreakPanel::HideEditBox()
		{
			OnHideEditBox();
		}

		IColorCategory ^ColorBreakPanel::GetItemAt(int y)
		{
			int index = GetIndexAt(y);
			if (index == -1)
			{
				return nullptr;
			}
			return _colorBreaks[index];
		}

		int ColorBreakPanel::GetIndexAt(int y)
		{
			if (y < 0)
			{
				return -1;
			}
			int index = _startIndex + Convert::ToInt32(Math::Floor(safe_cast<double>(y) / _itemHeight));
			if (index >= _colorBreaks->Count)
			{
				return -1;
			}
			return index;
		}

		Color ^ColorBreakPanel::BackColor::get()
		{

			return Panel::BackColor;
		}

		void ColorBreakPanel::BackColor::set(Color ^value)
		{

			Panel::BackColor = value;
			_backBrush = gcnew SolidBrush(value);
		}

		Color ^ColorBreakPanel::ErrorColor::get()
		{
			return _errorColor;
		}

		void ColorBreakPanel::ErrorColor::set(Color ^value)
		{
			_errorColor = value;
		}

		Color ^ColorBreakPanel::ForeColor::get()
		{
			return Panel::ForeColor;
		}

		void ColorBreakPanel::ForeColor::set(Color ^value)
		{
			Panel::ForeColor = value;
			_foreBrush = gcnew SolidBrush(value);
		}

		IList<IColorCategory^> ^ColorBreakPanel::ColorBreaks::get()
		{
			return _colorBreaks;
		}

		void ColorBreakPanel::ColorBreaks::set(IList<IColorCategory^> ^value)
		{
			_colorBreaks = value;
		}

		ColorPanelStyle ColorBreakPanel::ContentStyle::get()
		{
			return _contentStyle;
		}

		void ColorBreakPanel::ContentStyle::set(ColorPanelStyle value)
		{
			_contentStyle = value;
			Refresh();
		}

		TextBox ^ColorBreakPanel::EditBox::get()
		{
			return txtEditBox;
		}

		void ColorBreakPanel::EditBox::set(TextBox ^value)
		{
			txtEditBox = value;
		}

		bool ColorBreakPanel::IsEditing::get()
		{
			return _isEditing;
		}

		int ColorBreakPanel::ItemSpacing::get()
		{
			return _itemSpacing;
		}

		void ColorBreakPanel::ItemSpacing::set(int value)
		{
			_itemSpacing = value;
			Refresh();
		}

		int ColorBreakPanel::ItemHeight::get()
		{
			if (_itemHeight > 0)
			{
				return _itemHeight;
			}
			// This can be set to override normal behavior... otherwise calculate it
			return Convert::ToInt32(this->CreateGraphics().MeasureString("Test", Font)->Height) + ItemSpacing;
		}

		void ColorBreakPanel::ItemHeight::set(int value)
		{
			_itemHeight = value;
			Refresh();
		}

		Color ^ColorBreakPanel::HighlightColor::get()
		{
			return _highlightColor;
		}

		void ColorBreakPanel::HighlightColor::set(Color ^value)
		{
			_highlightColor = value;
			_highlightBrush = gcnew SolidBrush(value);
			Refresh();

		}

		Color ^ColorBreakPanel::HighlightTextColor::get()
		{
			return _highlightTextColor;
		}

		void ColorBreakPanel::HighlightTextColor::set(Color ^value)
		{
			_highlightTextColor = value;
			Refresh();
		}

		HorizontalAlignment ^ColorBreakPanel::HorizontalAlignment::get()
		{
			return _horizontalAlignment;
		}

		void ColorBreakPanel::HorizontalAlignment::set(HorizontalAlignment ^value)
		{
			_horizontalAlignment = value;
		}

		LayerTypes ^ColorBreakPanel::LayerType::get()
		{
			return _layerType;
		}

		void ColorBreakPanel::LayerType::set(LayerTypes ^value)
		{
			_layerType = value;
		}

		int ColorBreakPanel::StartIndex::get()
		{
			return _startIndex;
		}

		void ColorBreakPanel::StartIndex::set(int value)
		{
			_startIndex = value;
		}

		bool ColorBreakPanel::AutoScroll::get()
		{
			return Panel::AutoScroll;
		}

		void ColorBreakPanel::AutoScroll::set(bool value)
		{
			Panel::AutoScroll = value;
		}

		System::Drawing::Point ^ColorBreakPanel::AutoScrollOffset::get()
		{
			return Panel::AutoScrollOffset;
		}

		void ColorBreakPanel::AutoScrollOffset::set(System::Drawing::Point ^value)
		{
			Panel::AutoScrollOffset = value;
		}

		bool ColorBreakPanel::AllowDrop::get()
		{
			return Panel::AllowDrop;
		}

		void ColorBreakPanel::AllowDrop::set(bool value)
		{
			Panel::AllowDrop = value;
		}

		bool ColorBreakPanel::AutoSize::get()
		{
			return Panel::AutoSize;
		}

		void ColorBreakPanel::AutoSize::set(bool value)
		{
			Panel::AutoSize = value;
		}

		AutoSizeMode ^ColorBreakPanel::AutoSizeMode::get()
		{
			return Panel::AutoSizeMode;
		}

		void ColorBreakPanel::AutoSizeMode::set(AutoSizeMode ^value)
		{
			Panel::AutoSizeMode = value;
		}

		Image ^ColorBreakPanel::BackgroundImage::get()
		{
			return Panel::BackgroundImage;
		}

		void ColorBreakPanel::BackgroundImage::set(Image ^value)
		{
			Panel::BackgroundImage = value;
		}

		ImageLayout ^ColorBreakPanel::BackgroundImageLayout::get()
		{
			return Panel::BackgroundImageLayout;
		}

		void ColorBreakPanel::BackgroundImageLayout::set(ImageLayout ^value)
		{
			Panel::BackgroundImageLayout = value;
		}

		BindingContext ^ColorBreakPanel::BindingContext::get()
		{
			return Panel::BindingContext;
		}

		void ColorBreakPanel::BindingContext::set(BindingContext ^value)
		{
			Panel::BindingContext = value;
		}

		System::Windows::Forms::Layout::LayoutEngine ^ColorBreakPanel::LayoutEngine::get()
		{
			return Panel::LayoutEngine;
		}

		Size ^ColorBreakPanel::MaximumSize::get()
		{
			return Panel::MaximumSize;
		}

		void ColorBreakPanel::MaximumSize::set(Size ^value)
		{
			Panel::MaximumSize = value;
		}

		Size ^ColorBreakPanel::MinimumSize::get()
		{
			return Panel::MinimumSize;
		}

		void ColorBreakPanel::MinimumSize::set(Size ^value)
		{
			Panel::MinimumSize = value;
		}

		RightToLeft ^ColorBreakPanel::RightToLeft::get()
		{
			return Panel::RightToLeft;
		}

		void ColorBreakPanel::RightToLeft::set(RightToLeft ^value)
		{
			Panel::RightToLeft = value;
		}

		String ^ColorBreakPanel::Text::get()
		{
			return Panel::Text;
		}

		void ColorBreakPanel::Text::set(String ^value)
		{
			Panel::Text = value;
		}

		void ColorBreakPanel::ColorBreakPanel_MouseDown(Object ^sender, MouseEventArgs ^e)
		{
			IColorCategory ^brk;
			int index;

			if (txtEditBox->Focused && e->Button == MouseButtons->Left)
			{
				txtEditBox_Validating(sender, gcnew CancelEventArgs());
			}

			index = GetIndexAt(e->Y);

			if (index == -1 || index >= _colorBreaks->Count)
			{
				OnClearSelection();
				OnHideEditBox();
				OnRefresh();
				return;
			}

			if (e->Button == MouseButtons::Right && _contentStyle == ColorPanelStyle::Colors)
			{
				brk = _colorBreaks[index]->Copy();
				TopoGraphicxGIS::Forms::ColorPicker ^frm = gcnew TopoGraphicxGIS::Forms::ColorPicker(brk);
				if (frm->ShowDialog() != DialogResult::OK)
				{
					return;
				}
				_colorBreaks[index] = brk;
				OnDataChanged();
				OnRefresh();
			}



			if (e->Button == MouseButtons->Left)
			{

				brk = _colorBreaks[index];

				// Multi-select

				if ((Control::ModifierKeys & Keys->Control) == Keys->Control || (Control::ModifierKeys & Keys->Shift) == Keys->Shift)
				{
					_colorBreaks[index]->IsSelected = !_colorBreaks[index]->IsSelected;
					OnRefresh();
					return;
				}

				// If it isn't selected, don't try to change it yet.
				if (brk->IsSelected == false)
				{
					OnHideEditBox();
					OnClearSelection();
					brk->IsSelected = true;
					OnRefresh();
					return;
				}



				// After we select it, then we can change it.

				if (_contentStyle == ColorPanelStyle::Colors)
				{
					OnHideEditBox(); // hide the edit box from any other panels
					ColorDialog ^dlg = gcnew ColorDialog();
					dlg->AllowFullOpen = true;
					// to do frmMain.LoadCustomColors(dlg)
					if (dlg->ShowDialog() == DialogResult::OK)
					{
						// to do frmMain.SaveCustomColors(dlg)

						brk->LowColor = dlg->Color;
						brk->HighColor = brk->LowColor;
						OnDataChanged();
						OnRefresh();
					}
					return;
				}

				if (_contentStyle == ColorPanelStyle::Values)
				{
					OnHideEditBox(); // close the edit box of the oposing panel if it is open
					txtEditBox->Text = brk->ToString();

				}

				if (_contentStyle == ColorPanelStyle::Captions)
				{
					OnHideEditBox(); // close the edit box of the opposing panel if it is open
					txtEditBox->Text = brk->LegendText;
				}

				txtEditBox->SelectAll();
				txtEditBox->Location = gcnew Point(0, (index - _startIndex) * _itemHeight);
				txtEditBox->Size = gcnew Size(ClientRectangle->Width, _itemHeight);
				txtEditBox->Visible = true;
				txtEditBox->BringToFront();
				txtEditBox->Focus();
				_editIndex = index;
				OnRefresh();
			}


		}

		void ColorBreakPanel::DisposeObject(bool disposing)
		{
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
			if (_highlightBrush != nullptr)
			{
				delete _highlightBrush;
			}
			if (_highlightTextBrush != nullptr)
			{
				delete _highlightTextBrush;
			}
			if (_backBrush != nullptr)
			{
				delete _backBrush;
			}
			if (_foreBrush != nullptr)
			{
				delete _foreBrush;
			}
		}

		void ColorBreakPanel::OnClearSelection()
		{
			for each (IColorCategory ^cb in _colorBreaks)
			{
				cb->IsSelected = false;
			}
			SelectionCleared(this, gcnew EventArgs());
		}

		void ColorBreakPanel::OnDataChanged()
		{
			DataChanged(this, gcnew EventArgs());
		}

		void ColorBreakPanel::OnDrawItem(IColorCategory ^item, PaintEventArgs ^e)
		{

			Rectangle ^box;
			String ^text;
			Brush ^brush;

			// Draw background
			if (item->IsSelected)
			{
				Rectangle ^selection = e->ClipRectangle;
				//selection.Y = e.ClipRectangle.Top + _itemSpacing;
				//selection.Height = _itemHeight;
				e->Graphics.FillRectangle(_highlightBrush, e->ClipRectangle);
				brush = _highlightTextBrush;
			}
			else
			{
				if (_contentStyle == ColorPanelStyle::Values && _layerType == LayerTypes::Raster)
				{

					e->Graphics.FillRectangle(_errorBrush, e->ClipRectangle);

				}
				brush = _foreBrush;
			}


			// Establish bounds
			int left = Padding->Left;
			box = gcnew Rectangle(e->ClipRectangle->Left + left, e->ClipRectangle->Top + _itemSpacing, e->ClipRectangle->Width - left - Padding::Right, ItemHeight - _itemSpacing * 2);


			if (_contentStyle == ColorPanelStyle::Colors)
			{
				brush = gcnew System::Drawing::Drawing2D::LinearGradientBrush(box, item->LowColor, item->HighColor, System::Drawing::Drawing2D::LinearGradientMode::Horizontal);
				e->Graphics.FillRectangle(brush, box);
				delete brush; // this was newly created, so dispose it
				e->Graphics.DrawRectangle(Pens::Black, box);
				return;
			}



			else if (_contentStyle == ColorPanelStyle::Captions)
			{

				text = item->LegendText;
			}
			else
			{
				text = item->ToString();
			}


			if (_horizontalAlignment == HorizontalAlignment->Left)
			{

				e->Graphics.DrawString(text, Font, brush, box);
			}
			else if (_horizontalAlignment == HorizontalAlignment->Right)
			{
				// clip the visible region so we don't mess up padding
				e->Graphics.SetClip(box);
				int right = box->Right;
				SizeF ^measure = e->Graphics.MeasureString(text, Font);
				left = right - Convert::ToInt32(measure->Width);
				Rectangle ^extendedBox = gcnew Rectangle(left, box->Top, right - left, box->Height);
				e->Graphics.DrawString(text, Font, brush, extendedBox);
				e->Graphics.ResetClip();

			}
			else if (_horizontalAlignment == HorizontalAlignment->Center)
			{
				// clip the visible region so we don't mess up padding
				e->Graphics.SetClip(box);
				int mid = box->Left + box->Width / 2;
				int right = box->Right;
				SizeF ^measure = e->Graphics.MeasureString(text, Font);
				left = mid - Convert::ToInt32(measure->Width) / 2;
				Rectangle ^extendedBox = gcnew Rectangle(left, box->Top, right - left, box->Height);
				e->Graphics.DrawString(text, Font, brush, extendedBox);
				e->Graphics.ResetClip();

			}







		}

		void ColorBreakPanel::OnHideEditBox()
		{
			ValidateTextbox();
			_isEditing = false;
			_textBoxEdited = false;
			txtEditBox->Visible = false;
			EditBoxHidden(this, gcnew EventArgs());
			this->Focus();
		}

		void ColorBreakPanel::OnPaintBackground(PaintEventArgs ^e)
		{
			if (ColorBreaks == nullptr || ColorBreaks->Count == 0)
			{
				Panel::OnPaintBackground(e);
			}
		}

		void ColorBreakPanel::OnPaint(PaintEventArgs ^e)
		{
			if (ColorBreaks == nullptr || ColorBreaks->Count == 0)
			{
				Panel::OnPaint(e);
				return;
			}

			Bitmap ^bmp = gcnew Bitmap(ClientRectangle->Width, ClientRectangle->Height);
			Graphics ^backbuffer = Graphics::FromImage(bmp);

			// paint the entire background in the normal, non-selected color.
			backbuffer->FillRectangle(_backBrush, ClientRectangle);

			int yIndex = 0;



			for (int brk = _startIndex; brk < _colorBreaks->Count; brk++)
			{
				if (brk * ItemHeight > ClientRectangle->Height)
				{
					break;
				}

				Rectangle ^FullRectangle = gcnew Rectangle(0, Padding->Top + ItemHeight * yIndex, ClientRectangle->Width, ItemHeight);

				OnDrawItem(_colorBreaks[brk], gcnew PaintEventArgs(backbuffer, FullRectangle));

				yIndex++;
			}
			e->Graphics.DrawImage(bmp, 0, 0);


		}

		void ColorBreakPanel::OnRefresh()
		{
			this->Refresh();
			Refreshed(this, gcnew EventArgs());
		}

		void ColorBreakPanel::UpdateValues()
		{
			if (_textBoxEdited == false || _editIndex == -1)
			{
				return;
			}
			IColorCategory ^brk = _colorBreaks[_editIndex];
			if (_contentStyle == ColorPanelStyle::Captions)
			{
				brk->LegendText = txtEditBox->Text;
				OnDataChanged();
				return;
			}

			String ^val1, ^val2;
			if (txtEditBox->Text->Length == 0)
			{
				brk->Minimum = 0.0;
				brk->Maximum = 0.0;
				return;
			}
			int i = txtEditBox->Text->IndexOf(" - ");
			int j = txtEditBox->Text->IndexOf("-", 1);
			if (i > 0)
			{
				val1 = txtEditBox->Text->Substring(0, i)->Trim();
				val2 = txtEditBox->Text->Substring(i + 3)->Trim();
				brk->Minimum = val1;
				brk->Maximum = val2;
			}
			if (j > 0)
			{
				val1 = txtEditBox->Text->Substring(0, j)->Trim();
				val2 = txtEditBox->Text->Substring(j + 1)->Trim();
				brk->LowValue = val1;
				brk->HighValue = val2;
			}
			else
			{
				brk->LowValue = txtEditBox->Text->Trim();
				brk->HighValue = txtEditBox->Text->Trim();
			}

			OnDataChanged();
		}
	}
}
