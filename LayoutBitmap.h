//********************************************************************************************************
// Product Name: MapWindow.Layout.Elements.LayoutBitmap
// Description:  The MapWindow LayoutBitmap element, holds bitmaps loaded from disk for the layout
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
// The Original Code is MapWindow.dll Version 6.0
//
// The Initial Developer of this Original Code is Brian Marchionni. Created in Jul, 2009.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
// ------------------|------------|---------------------------------------------------------------
// Ted Dunsford      | 8/28/2009  | Cleaned up some code formatting using resharper
//********************************************************************************************************

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Design;
using namespace System::ComponentModel;

namespace TopoGraphicxGIS {
    /// <summary>
    /// The layout bitmap provides the ability to add any custom image to the layout
    /// </summary>
	public ref class LayoutBitmap : LayoutElement 
    {
	private: String^ _filename;
	private: Bitmap^ _bitmap;
	private: bool _draft;
	private: bool _preserveAspectRatio;

#pragma region ------------------ Public Properties

        /// <summary>
        /// Preserves the aspect ratio if this boolean is true, otherwise it allows stretching of
        /// the bitmap to occur
        /// </summary>
        
	public: [Browsable(true), Category("Symbol")] 
		property bool PreserveAspectRatio
        {
            bool get() { return _preserveAspectRatio; }
            void set(bool value) { _preserveAspectRatio = value; 
			UpdateThumbnail(); 
			OnInvalidate(); }
        }

        /// <summary>
        /// Gets or sets the string filename of the bitmap to use
        /// </summary>
	public: 
		[Browsable(true), Editor(typeof(System::Windows::Forms::Design::FileNameEditor), typeof(UITypeEditor)), Category("Symbol")]
        property String Filename
        {
            String get() { return _filename; }
            void set(String value)
            {
                try
                {
                    gcnew Bitmap(value);
                    _filename = value;
                    if (_bitmap != nullptr) _bitmap->Dispose();
                    _bitmap = gcnew Bitmap(_filename);
                }
                catch
                {
                    _filename = "";
                }
                UpdateThumbnail();
                OnInvalidate();
            }
        }

        /// <summary>
        /// Allows for a faster but lower quality bitmap to be rendered to the screen
        /// and a higher quality bitmap to be printed during actual printing.
        /// </summary>
	public: 
		[Browsable(true), Category("Behavior")]
         property bool Draft
        {
            bool get() { return _draft; }
            void set(bool value)
            {
                _draft = value;
                if (_draft)
                {
                    if (_bitmap != nullptr) _bitmap->Dispose();
                    _bitmap = nullptr;
                }
                else
                {
                    if (System::IO::File::Exists(_filename))
                        _bitmap = gcnew Bitmap(_filename);
                }
                OnInvalidate();
            }
        }

#pragma endregion

      #pragma region ------------------- public methods
        
        /// <summary>
        /// Constructor
        /// </summary>
	public: LayoutBitmap()
        {
            ResizeStyle = ResizeStyle::HandledInternally;
            _preserveAspectRatio = true;
            Name = "Bitmap";
            _draft = true;
            _filename = "";
            ResizeStyle = ResizeStyle::StretchToFit;
        }
	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~LayoutBitmap()
		{
			if (components)
			{
				delete components;
			}
		}

        /// <summary>
        /// This gets called to instruct the element to draw itself in the appropriate spot of the graphics object
        /// </summary>
        /// <param name="g">The graphics object to draw to</param>
        /// <param name="printing">Boolean, true if this is being drawn to a print document</param>
		public:
		override void Draw(Graphics^ g, bool printing)
        {
            //When printing we use this code
            if (printing)
            {
                Bitmap^ original = gcnew Bitmap(_filename);
                if (_preserveAspectRatio)
                {
                    if ((Size->Width / original->Width) < (Size->Height / original->Height))
                        g->DrawImage(original, gcnew RectangleF(LocationF->X, LocationF->Y, Size->Width, Size->Width * original->Height / original->Width));
                    else
                        g->DrawImage(original, gcnew RectangleF(LocationF->X, LocationF->Y, Size->Height * original->Width / original->Height, Size->Height));
                }
                else
                    g->DrawImage(original, gcnew RectangleF(LocationF->X, LocationF->Y, Size->Width, Size->Height));
                original->Dispose();
                return;
            }

            if (Resizing == false && Draft)
            {
                if (System::IO::File::Exists(_filename))
                {
                    if ((_bitmap == nullptr) || (_bitmap != nullptr && _bitmap->Width != Convert.ToInt32(Size->Width)))
                    {
                        Bitmap^ original = gcnew Bitmap(_filename);
                        if (_bitmap != nullptr) _bitmap->Dispose();
                        _bitmap = gcnew Bitmap(Convert::ToInt32(Size->Width), Convert::ToInt32(Size->Width * original->Height / original->Width), System::Drawing::Imaging::PixelFormat::Format32bppArgb);
                        Graphics^ graph = Graphics::FromImage(_bitmap);
                        graph->DrawImage(original, 0, 0, _bitmap->Width, _bitmap->Height);
                        original->Dispose();
                        graph->Dispose();
                    }
                }
            }

            if (_bitmap == nullptr) return;
            if (_preserveAspectRatio)
            {
                if ((Size->Width / _bitmap->Width) < (Size->Height / _bitmap->Height))
                    g->DrawImage(_bitmap, gcnew RectangleF(LocationF->X, LocationF->Y, Size->Width, Size->Width * _bitmap->Height / _bitmap->Width));
                else
                    g->DrawImage(_bitmap, gcnew RectangleF(LocationF->X, LocationF->Y, Size->Height * _bitmap->Width / _bitmap->Height, Size->Height));
            }
            else
                g->DrawImage(_bitmap, gcnew RectangleF(LocationF->X, LocationF->Y, Size->Width, Size->Height));
        }

      #pragma endregion
    }
}
