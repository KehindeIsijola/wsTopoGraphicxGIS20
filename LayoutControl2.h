#pragma once
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Drawing::Printing;
using namespace System::Windows::Forms;
using namespace System::Diagnostics;
using namespace System::Xml;
using namespace MapWindow::Layout::Elements;
using namespace MapWindow::Forms;
namespace MapWindow {
	namespace Layout {
		class LayoutControl : public UserControl {
		private:
			std::string _filename;
			std::shared_ptr<SmoothingMode> _drawingQuality;
			bool _showMargin;
			std::shared_ptr<PointF> _paperLocation;
			float _zoom = 0.0f;
			std::shared_ptr<RectangleF> _mouseBox;
			std::shared_ptr<Edge> _resizeSelectedEdge;
			std::shared_ptr<Bitmap> _resizeTempBitmap;
			std::shared_ptr<PointF> _mouseStartPoint;
			std::shared_ptr<PointF> _lastMousePoint;
			std::shared_ptr<MouseMode> _mouseMode;
			bool _suppressLEinvalidate;
			std::shared_ptr<HScrollBar> _hScrollBar;
			std::shared_ptr<VScrollBar> _vScrollBar;
			std::shared_ptr<Panel> _hScrollBarPanel;
			const std::vector<std::shared_ptr<LayoutElement>> _layoutElements;
			const std::vector<std::shared_ptr<LayoutElement>> _selectedLayoutElements;
			std::shared_ptr<LayoutElement> _elementToAddWithMouse;
			std::shared_ptr<LayoutMenuStrip> _layoutMenuStrip;
			std::shared_ptr<LayoutPropertyGrid> _layoutPropertyGrip;
			std::shared_ptr<LayoutZoomToolStrip> _layoutZoomToolStrip;
			std::shared_ptr<LayoutListBox> _layoutListBox;
			std::shared_ptr<LayoutDocToolStrip> _layoutDocToolStrip;
			std::shared_ptr<LayoutInsertToolStrip> _layoutInsertToolStrip;
			std::shared_ptr<LayoutMapToolStrip> _layoutMapToolStrip;
			std::shared_ptr<ContextMenu> _contextMenuRight;
			std::shared_ptr<MenuItem> _cMnuMoveUp;
			std::shared_ptr<Map> _mapControl;
			std::shared_ptr<MenuItem> _cMnuMoveDown;
			std::shared_ptr<MenuItem> _menuItem2;
			std::shared_ptr<MenuItem> _cMnuSelAli;
			std::shared_ptr<MenuItem> _cMnuMarAli;
			std::shared_ptr<MenuItem> _menuItem4;
			std::shared_ptr<MenuItem> _cMnuDelete;
			std::shared_ptr<MenuItem> _cMnuSelLeft;
			std::shared_ptr<MenuItem> _cMnuSelRight;
			std::shared_ptr<MenuItem> _cMnuSelTop;
			std::shared_ptr<MenuItem> _cMnuSelBottom;
			std::shared_ptr<MenuItem> _cMnuSelHor;
			std::shared_ptr<MenuItem> _cMnuSelVert;
			std::shared_ptr<MenuItem> _cMnuMargLeft;
			std::shared_ptr<MenuItem> _cMnuMargRight;
			std::shared_ptr<MenuItem> _cMnuMargTop;
			std::shared_ptr<MenuItem> _cMnuMargBottom;
			std::shared_ptr<MenuItem> _cMnuMargHor;
			std::shared_ptr<MenuItem> _cMnuMargVert;
			std::shared_ptr<MenuItem> _menuItem19;
			std::shared_ptr<MenuItem> _cMnuSelFit;
			std::shared_ptr<MenuItem> _cMnuMarFit;
			std::shared_ptr<MenuItem> _cMnuSelWidth;
			std::shared_ptr<MenuItem> _cMnuSelHeight;
			std::shared_ptr<MenuItem> _cMnuMargWidth;
			std::shared_ptr<MenuItem> _cMnuMargHeight;
			std::shared_ptr<PrinterSettings> _printerSettings;
			__declspec(property(get = GetPaperWidth))
				int32_t PaperWidth;
			int32_t GetPaperWidth() const;
			__declspec(property(get = GetPaperHeight))
				int32_t PaperHeight;
			int32_t GetPaperHeight() const;
			void PrintPage(Object sender, const std::shared_ptr<PrintPageEventArgs>& e);
			PointF ScreenToPaper(const std::shared_ptr<PointF>& screen);
			PointF ScreenToPaper(float screenX, float screenY);
			RectangleF ScreenToPaper(const std::shared_ptr<RectangleF>& screen);
			RectangleF ScreenToPaper(float screenX, float screenY, float screenW, float screenH);
			PointF PaperToScreen(const std::shared_ptr<PointF>& paper);
			PointF PaperToScreen(float paperX, float paperY);
			RectangleF PaperToScreen(const std::shared_ptr<RectangleF>& paper);
			RectangleF PaperToScreen(float paperX, float paperY, float paperW, float paperH);
			void CenterPaperOnPoint(const std::shared_ptr<PointF>& centerPoint);
			void UpdateScrollBars();
			static Edge IntersectElementEdge(const std::shared_ptr<RectangleF>& screen, const std::shared_ptr<PointF>& pt, float limit);
			void LeInvalidated(Object sender, const std::shared_ptr<EventArgs>& e);
			void LayoutControl_Resize(Object sender, const std::shared_ptr<EventArgs>& e);
			void vScrollBar_Scroll(Object sender, const std::shared_ptr<ScrollEventArgs>& e);
			void hScrollBar_Scroll(Object sender, const std::shared_ptr<ScrollEventArgs>& e);
			void LayoutControl_KeyUp(Object sender, const std::shared_ptr<KeyEventArgs>& e);
			void LayoutControl_MouseDown(Object sender, const std::shared_ptr<MouseEventArgs>& e);
			void LayoutControl_MouseUp(Object sender, const std::shared_ptr<MouseEventArgs>& e);
			void LayoutControl_MouseMove(Object sender, const std::shared_ptr<MouseEventArgs>& e);
			void OnFilenameChanged(const std::shared_ptr<EventArgs>& e);
			void OnZoomChanged(const std::shared_ptr<EventArgs>& e);
			void OnSelectionChanged(const std::shared_ptr<EventArgs>& e);
			void OnElementsChanged(const std::shared_ptr<EventArgs>& e);
			void cMnuMoveUp_Click(Object sender, const std::shared_ptr<EventArgs>& e);
			void cMnuMoveDown_Click(Object sender, const std::shared_ptr<EventArgs>& e);
			void cMnuDelete_Click(Object sender, const std::shared_ptr<EventArgs>& e);
			void cMnuSelLeft_Click(Object sender, const std::shared_ptr<EventArgs>& e);
			void cMnuSelRight_Click(Object sender, const std::shared_ptr<EventArgs>& e);
			void cMnuMargLeft_Click(Object sender, const std::shared_ptr<EventArgs>& e);
			void cMnuMargRight_Click(Object sender, const std::shared_ptr<EventArgs>& e);
			void cMnuMargTop_Click(Object sender, const std::shared_ptr<EventArgs>& e);
			void cMnuMargBottom_Click(Object sender, const std::shared_ptr<EventArgs>& e);
			void cMnuSelTop_Click(Object sender, const std::shared_ptr<EventArgs>& e);
			void cMnuSelBottom_Click(Object sender, const std::shared_ptr<EventArgs>& e);
			void cMnuSelHor_Click(Object sender, const std::shared_ptr<EventArgs>& e);
			void cMnuSelVert_Click(Object sender, const std::shared_ptr<EventArgs>& e);
			void cMnuMargHor_Click(Object sender, const std::shared_ptr<EventArgs>& e);
			void cMnuMargVert_Click(Object sender, const std::shared_ptr<EventArgs>& e);
			void cMnuSelWidth_Click(Object sender, const std::shared_ptr<EventArgs>& e);
			void cMnuSelHeight_Click(Object sender, const std::shared_ptr<EventArgs>& e);
			void cMnuMargWidth_Click(Object sender, const std::shared_ptr<EventArgs>& e);
			void cMnuMargHeight_Click(Object sender, const std::shared_ptr<EventArgs>& e);
			std::shared_ptr<IContainer> components;
			void InitializeComponent();
		protected:
			void OnPaint(const std::shared_ptr<PaintEventArgs>& e);
			void OnPaintBackground(const std::shared_ptr<PaintEventArgs>& e);
			void Dispose(bool disposing);
		public:
			__declspec(property(get = GetSelectedLayoutElements))
				std::vector<std::shared_ptr<LayoutElement>> SelectedLayoutElements;
			std::vector<std::shared_ptr<LayoutElement>> GetSelectedLayoutElements() const;
			__declspec(property(get = GetLayoutElements))
				std::vector<std::shared_ptr<LayoutElement>> LayoutElements;
			std::vector<std::shared_ptr<LayoutElement>> GetLayoutElements() const;
			__declspec(property(get = GetFilename, put = SetFilename))
				std::string Filename;
			std::string GetFilename() const;
			void SetFilename(std::string);
			__declspec(property(get = GetPrinterSettings, put = SetPrinterSettings))
				std::shared_ptr<PrinterSettings> PrinterSettings;
			std::shared_ptr<PrinterSettings> GetPrinterSettings() const;
			void SetPrinterSettings(std::shared_ptr<PrinterSettings>);
			__declspec(property(get = GetLayoutMenuStrip, put = SetLayoutMenuStrip))
				std::shared_ptr<LayoutMenuStrip> LayoutMenuStrip;
			std::shared_ptr<LayoutMenuStrip> GetLayoutMenuStrip() const;
			void SetLayoutMenuStrip(std::shared_ptr<LayoutMenuStrip>);
			__declspec(property(get = GetLayoutPropertyGrip, put = SetLayoutPropertyGrip))
				std::shared_ptr<LayoutPropertyGrid> LayoutPropertyGrip;
			std::shared_ptr<LayoutPropertyGrid> GetLayoutPropertyGrip() const;
			void SetLayoutPropertyGrip(std::shared_ptr<LayoutPropertyGrid>);
			__declspec(property(get = GetMapControl, put = SetMapControl))
				std::shared_ptr<Map> MapControl;
			std::shared_ptr<Map> GetMapControl() const;
			void SetMapControl(std::shared_ptr<Map>);
			__declspec(property(get = GetLayoutZoomToolStrip, put = SetLayoutZoomToolStrip))
				std::shared_ptr<LayoutZoomToolStrip> LayoutZoomToolStrip;
			std::shared_ptr<LayoutZoomToolStrip> GetLayoutZoomToolStrip() const;
			void SetLayoutZoomToolStrip(std::shared_ptr<LayoutZoomToolStrip>);
			__declspec(property(get = GetLayoutListBox, put = SetLayoutListBox))
				std::shared_ptr<LayoutListBox> LayoutListBox;
			std::shared_ptr<LayoutListBox> GetLayoutListBox() const;
			void SetLayoutListBox(std::shared_ptr<LayoutListBox>);
			__declspec(property(get = GetLayoutDocToolStrip, put = SetLayoutDocToolStrip))
				std::shared_ptr<LayoutDocToolStrip> LayoutDocToolStrip;
			std::shared_ptr<LayoutDocToolStrip> GetLayoutDocToolStrip() const;
			void SetLayoutDocToolStrip(std::shared_ptr<LayoutDocToolStrip>);
			__declspec(property(get = GetLayoutInsertToolStrip, put = SetLayoutInsertToolStrip))
				std::shared_ptr<LayoutInsertToolStrip> LayoutInsertToolStrip;
			std::shared_ptr<LayoutInsertToolStrip> GetLayoutInsertToolStrip() const;
			void SetLayoutInsertToolStrip(std::shared_ptr<LayoutInsertToolStrip>);
			__declspec(property(get = GetLayoutMapToolStrip, put = SetLayoutMapToolStrip))
				std::shared_ptr<LayoutMapToolStrip> LayoutMapToolStrip;
			std::shared_ptr<LayoutMapToolStrip> GetLayoutMapToolStrip() const;
			void SetLayoutMapToolStrip(std::shared_ptr<LayoutMapToolStrip>);
			__declspec(property(get = GetShowMargin, put = SetShowMargin))
				bool ShowMargin;
			bool GetShowMargin() const;
			void SetShowMargin(bool);
			__declspec(property(get = GetZoom, put = SetZoom))
				float Zoom;
			float GetZoom() const;
			void SetZoom(float);
			__declspec(property(get = GetDrawingQuality, put = SetDrawingQuality))
				std::shared_ptr<SmoothingMode> DrawingQuality;
			std::shared_ptr<SmoothingMode> GetDrawingQuality() const;
			void SetDrawingQuality(std::shared_ptr<SmoothingMode>);
			__declspec(property(get = GetMapPanMode, put = SetMapPanMode))
				bool MapPanMode;
			bool GetMapPanMode() const;
			void SetMapPanMode(bool);
			void RemoveFromLayout(const std::shared_ptr<LayoutElement>& le);
			void ClearLayout();
			void AddToSelection(const std::shared_ptr<LayoutElement>& le);
			void AddToSelection(const std::vector<std::shared_ptr<LayoutElement>>& le);
			void RemoveFromSelection(const std::shared_ptr<LayoutElement>& le);
			void ClearSelection();
			LayoutControl();
			void NewLayout(bool promptSave);
			void LoadLayout(bool promptSave);
			void LoadLayout(const std::string& filename);
			void CloseLayout();
			void SaveLayout(bool promptSaveAs);
			void SaveLayout(const std::string& filename);
			void AddToLayout(const std::shared_ptr<LayoutElement>& le);
			void ShowChoosePrinterDialog();
			void ShowPageSetupDialog();
			void Print();
			void RefreshElements();
			void ZoomIn();
			void ZoomOut();
			void ZoomFitToScreen();
			static void ZoomInMap(const std::shared_ptr<LayoutMap>& lm);
			static void ZoomOutMap(const std::shared_ptr<LayoutMap>& lm);
			static void ZoomFullExtentMap(const std::shared_ptr<LayoutMap>& lm);
			static void ZoomFullViewExtentMap(const std::shared_ptr<LayoutMap>& lm);
			void PanMap(const std::shared_ptr<LayoutMap>& lm, float x, float y);
			void DeleteSelected();
			void InvertSelection();
			void MoveSelectionUp();
			void MoveSelectionDown();
			void SelectAll();
			void AddElementWithMouse(const std::shared_ptr<LayoutElement>& le);
			virtual LayoutElement CreateMapElement();
			virtual LayoutElement CreateLegendElement();
			virtual LayoutElement CreateScaleBarElement();
			virtual void ConvertSelectedToBitmap();
			virtual void ConvertElementToBitmap(const std::shared_ptr<LayoutElement>& le, const std::string& filename);
			void AlignElements(const std::vector<std::shared_ptr<LayoutElement>>& elements, const std::shared_ptr<Alignments>& side, bool margin);
			void MatchElementsSize(const std::vector<std::shared_ptr<LayoutElement>>& elements, const std::shared_ptr<Fit>& axis, bool margin);
		};
	} /* MapWindow*/
} /* Layout*/
