MapWindowLayout
#include <LayoutControl.h>


UserControlstd::string _filename;
SmoothingMode _drawingQuality;
bool _showMargin;
PointF _paperLocation;
float _zoom;
RectangleF _mouseBox;
Edge _resizeSelectedEdge;
Bitmap _resizeTempBitmap;
PointF _mouseStartPoint;
PointF _lastMousePoint;
MouseMode _mouseMode;
bool _suppressLEinvalidate;
HScrollBar _hScrollBar;
VScrollBar _vScrollBar;
Panel _hScrollBarPanel;
std::vector<std::shared_ptr<LayoutElement>> _layoutElements = LayoutElement;
std::vector<std::shared_ptr<LayoutElement>> _selectedLayoutElements = LayoutElement;
LayoutElement _elementToAddWithMouse;
LayoutMenuStrip _layoutMenuStrip;
LayoutPropertyGrid _layoutPropertyGrip;
LayoutZoomToolStrip _layoutZoomToolStrip;
LayoutListBox _layoutListBox;
LayoutDocToolStrip _layoutDocToolStrip;
LayoutInsertToolStrip _layoutInsertToolStrip;
LayoutMapToolStrip _layoutMapToolStrip;
ContextMenu _contextMenuRight;
MenuItem _cMnuMoveUp;
_mapControl;
MenuItem _cMnuMoveDown;
MenuItem _menuItem2;
MenuItem _cMnuSelAli;
MenuItem _cMnuMarAli;
MenuItem _menuItem4;
MenuItem _cMnuDelete;
MenuItem _cMnuSelLeft;
MenuItem _cMnuSelRight;
MenuItem _cMnuSelTop;
MenuItem _cMnuSelBottom;
MenuItem _cMnuSelHor;
MenuItem _cMnuSelVert;
MenuItem _cMnuMargLeft;
MenuItem _cMnuMargRight;
MenuItem _cMnuMargTop;
MenuItem _cMnuMargBottom;
MenuItem _cMnuMargHor;
MenuItem _cMnuMargVert;
MenuItem _menuItem19;
MenuItem _cMnuSelFit;
MenuItem _cMnuMarFit;
MenuItem _cMnuSelWidth;
MenuItem _cMnuSelHeight;
MenuItem _cMnuMargWidth;
MenuItem _cMnuMargHeight;
PrinterSettings _printerSettings;
std::shared_ptr<EventHandler> ElementsChanged;
std::shared_ptr<EventHandler> SelectionChanged;
std::shared_ptr<EventHandler> ZoomChanged;
std::shared_ptr<EventHandler> FilenameChanged;
std::vector<std::shared_ptr<LayoutElement>>std::vector<std::shared_ptr<LayoutElement>>std::stringstd::shared_ptr<PrinterSettings>std::shared_ptr<LayoutMenuStrip>std::shared_ptr<LayoutPropertyGrid>std::shared_ptr<Map>std::shared_ptr<LayoutZoomToolStrip>std::shared_ptr<LayoutListBox>std::shared_ptr<LayoutDocToolStrip>std::shared_ptr<LayoutInsertToolStrip>std::shared_ptr<LayoutMapToolStrip>boolfloatstd::shared_ptr<SmoothingMode>boolint32_tint32_tvoid LayoutControl::RemoveFromLayout(const std::shared_ptr<LayoutElement>& le)
{
	_selectedLayoutElements.Remove(le)OnSelectionChanged(null)_layoutElements.Remove(le)OnElementsChanged(null)Invalidate(new Region(PaperToScreen(le.Rectangle)))
}

void LayoutControl::ClearLayout()
{
	_selectedLayoutElements.Clear()OnSelectionChanged(null)_layoutElements.Clear()OnElementsChanged(null)Invalidate()
}

void LayoutControl::AddToSelection(const std::shared_ptr<LayoutElement>& le)
{
	_selectedLayoutElements.Add(le)Invalidate(new Region(PaperToScreen(le.Rectangle)))OnSelectionChanged(null)
}

void LayoutControl::AddToSelection(const std::vector<std::shared_ptr<LayoutElement>>& le)
{
	_selectedLayoutElements.AddRange(le)Invalidate()OnSelectionChanged(null)
}

void LayoutControl::RemoveFromSelection(const std::shared_ptr<LayoutElement>& le)
{
	_selectedLayoutElements.Remove(le)Invalidate(new Region(PaperToScreen(le.Rectangle)))OnSelectionChanged(null)
}

void LayoutControl::ClearSelection()
{
	_selectedLayoutElements.Clear()Invalidate()OnSelectionChanged(null)
}

LayoutControl::LayoutControl()
{
	InitializeComponent()  _printerSettings = PrinterSettings;
	_filename = std::string("");
	PageSetupForm tempForm = PageSetupForm_printerSettings;
	tempForm.OK_Button_Click(null, null)  _drawingQuality = SmoothingMode->HighQuality;
	_zoom = 1;
	ZoomFitToScreen()
}
void LayoutControl::NewLayout(bool promptSave)
{
	_layoutElements->Count0promptSave  DialogResult dr = MessageBox.Show(this, MessageStrings.LayoutSaveFirst, "MapWindow Print Layout", MessageBoxButtons.YesNoCancel);
	drDialogResult->Cancel  return;
	drDialogResult->YesSaveLayout(true)ClearLayout()  Filename = std::string("");
}

void LayoutControl::LoadLayout(bool promptSave)
{
	_layoutElements->Count0promptSave  DialogResult dr = MessageBox.Show(this, MessageStrings.LayoutSaveFirst, "MapWindow Print Layout", MessageBoxButtons.YesNoCancel);
	drDialogResult->Cancel  return;
	drDialogResult->OKSaveLayout(true)  OpenFileDialog ofd = OpenFileDialog;
	ofd->Title = MessageStrings->LayoutLoadDialogTitle;
	ofd->CheckFileExists = true;
	ofd->Filter = std::string("MapWindow Layout File (*.mwl)|*.mwl");
	ofd->Multiselect = false;
	ofd.ShowDialog(this)DialogResult->OKLoadLayout(ofd.FileName)ExceptionMessageBox.Show(MessageStrings.LayoutErrorLoad + e.Message, "MapWindow Print Layout", MessageBoxButtons.OK, MessageBoxIcon.Error)
}

void LayoutControl::LoadLayout(const std::string& filename)
{
	XmlDocument layoutXmlDoc = XmlDocument;
	layoutXmlDoc.Load(filename)  XmlElement root = layoutXmlDoc->DocumentElement;
	std::vector<std::shared_ptr<LayoutElement>> loadList = LayoutElement;
	rootnullroot->Namestd::string("MapWindowLayout")  XmlNode child = root->LastChild;
	childnull  LayoutElement newLe = null;
	child->ChildNodes0->NamenewLenull  newLe->Name = child->Attributesstd::string("Name")->Value;
	newLe->Invalidated = LeInvalidated;
	newLe->Rectangle = RectangleFfloat.Parse(child.Attributes["RectangleX"].Value, System.Globalization.CultureInfo.InvariantCulture)float.Parse(child.Attributes["RectangleY"].Value, System.Globalization.CultureInfo.InvariantCulture)float.Parse(child.Attributes["RectangleWidth"].Value, System.Globalization.CultureInfo.InvariantCulture)float.Parse(child.Attributes["RectangleHeight"].Value, System.Globalization.CultureInfo.InvariantCulture);
	newLe->ResizeStyle = ResizeStyleEnum.Parse(typeof(ResizeStyle), child.Attributes["ResizeStyle"].Value);
	loadList.Insert(0, newLe)  child = child->PreviousSibling;
	child = root->LastChild;
	int32_t i = loadList->Count1;
	i0ichildnull  XmlNode innerChild = child->ChildNodes0;
	loadListiLayoutBitmap  LayoutBitmap lb = loadListiLayoutBitmap;
	lbnull  lb->Filename = innerChild->Attributesstd::string("Filename")->Value;
	lb->PreserveAspectRatio = Convert.ToBoolean(innerChild.Attributes["PreserveAspectRatio"].Value);
	lb->Draft = Convert.ToBoolean(innerChild.Attributes["Draft"].Value);
	loadListiLayoutLegend  LayoutLegend ll = loadListiLayoutLegend;
	llnull  ll->LayoutControl = ;
	ll->TextHint = SystemDrawingTextTextRenderingHintEnum.Parse(typeof(System.Drawing.Text.TextRenderingHint), innerChild.Attributes["TextHint"].Value);
	ll->Color = ColorTypeDescriptor.GetConverter(typeof(Color)).ConvertFromInvariantString(innerChild.Attributes["Color"].Value);
	ll->Font = FontTypeDescriptor.GetConverter(typeof(Font)).ConvertFromString(innerChild.Attributes["Font"].Value);
	int32_t mapIndex = Convert.ToInt32(innerChild.Attributes["Map"].Value);
	mapIndex0llnull  ll->Map = loadListmapIndexLayoutMap;
	std::string layStr = innerChild->Attributesstd::string("Layers")->Value;
	std::vector<int32_t> layers = ;
	layStr.EndsWith("|")  layStr = layStr.TrimEnd("|".ToCharArray());
	layers.Add((int)TypeDescriptor.GetConverter(typeof(int)).ConvertFromString(layStr.Substring(layStr.LastIndexOf("|") + 1)))  layStr = layStr.Substring(0, layStr.LastIndexOf("|") + 1);
	llnull  ll->NumColumns = TypeDescriptor.GetConverter(typeof(int)).ConvertFromString(innerChild.Attributes["NumColumns"].Value);
	ll->Layers = layers;
	loadListiLayoutMap  LayoutMap lm = loadListiLayoutMap;
	env = GeometriesEnvelope;
	env->Minimum->X = TypeDescriptor.GetConverter(typeof(double)).ConvertFromInvariantString(innerChild.Attributes["EnvelopeXmin"].Value);
	env->Minimum->Y = TypeDescriptor.GetConverter(typeof(double)).ConvertFromInvariantString(innerChild.Attributes["EnvelopeYmin"].Value);
	env->Maximum->X = TypeDescriptor.GetConverter(typeof(double)).ConvertFromInvariantString(innerChild.Attributes["EnvelopeXmax"].Value);
	env->Maximum->Y = TypeDescriptor.GetConverter(typeof(double)).ConvertFromInvariantString(innerChild.Attributes["EnvelopeYmax"].Value);
	lmnull  lm->Envelope = env;
	loadListiLayoutNorthArrow  LayoutNorthArrow na = loadListiLayoutNorthArrow;
	nanull  na->Color = ColorTypeDescriptor.GetConverter(typeof(Color)).ConvertFromInvariantString(innerChild.Attributes["Color"].Value);
	na->NorthArrowStyle = NorthArrowStyleEnum.Parse(typeof(NorthArrowStyle), innerChild.Attributes["Style"].Value);
	innerChild->Attributesstd::string("Rotation")null  na->Rotation = TypeDescriptor.GetConverter(typeof(float)).ConvertFromInvariantString(innerChild.Attributes["Rotation"].Value);
	loadListiLayoutRectangle  LayoutRectangle lr = loadListiLayoutRectangle;
	lrnull  lr->Color = ColorTypeDescriptor.GetConverter(typeof(Color)).ConvertFromString(innerChild.Attributes["Color"].Value);
	lr->BackColor = ColorTypeDescriptor.GetConverter(typeof(Color)).ConvertFromString(innerChild.Attributes["BackColor"].Value);
	lr->OutlineWidth = Convert.ToInt32(innerChild.Attributes["OutlineWidth"].Value);
	loadListiLayoutScaleBar  LayoutScaleBar lsc = loadListiLayoutScaleBar;
	lscnull  lsc->LayoutControl = ;
	lsc->TextHint = SystemDrawingTextTextRenderingHintEnum.Parse(typeof(System.Drawing.Text.TextRenderingHint), innerChild.Attributes["TextHint"].Value);
	lsc->Color = ColorTypeDescriptor.GetConverter(typeof(Color)).ConvertFromString(innerChild.Attributes["Color"].Value);
	lsc->Font = FontTypeDescriptor.GetConverter(typeof(Font)).ConvertFromString(innerChild.Attributes["Font"].Value);
	lsc->BreakBeforeZero = Convert.ToBoolean(innerChild.Attributes["BreakBeforeZero"].Value);
	lsc->NumberOfBreaks = Convert.ToInt32(innerChild.Attributes["NumberOfBreaks"].Value);
	lsc->Unit = ScaleBarUnitsEnum.Parse(typeof(ScaleBarUnits), innerChild.Attributes["Unit"].Value);
	lsc->UnitText = innerChild->Attributesstd::string("UnitText")->Value;
	int32_t mapIndex = Convert.ToInt32(innerChild.Attributes["Map"].Value);
	mapIndex0lscnull  lsc->Map = loadListmapIndexLayoutMap;
	loadListiLayoutText  LayoutText lt = loadListiLayoutText;
	ltnull  lt->TextHint = SystemDrawingTextTextRenderingHintEnum.Parse(typeof(System.Drawing.Text.TextRenderingHint), innerChild.Attributes["TextHint"].Value);
	lt->Color = ColorTypeDescriptor.GetConverter(typeof(Color)).ConvertFromString(innerChild.Attributes["Color"].Value);
	lt->Font = FontTypeDescriptor.GetConverter(typeof(Font)).ConvertFromString(innerChild.Attributes["Font"].Value);
	lt->ContentAlignment = ContentAlignmentTypeDescriptor.GetConverter(typeof(ContentAlignment)).ConvertFromString(innerChild.Attributes["ContentAlignment"].Value);
	lt->Text = innerChild->Attributesstd::string("Text")->Value;
	childnull  child = child->PreviousSibling;
	_layoutElements.Clear()_selectedLayoutElements.Clear()_layoutElements.InsertRange(0, loadList)  Filename = filename;
	Invalidate()OnElementsChanged(null)
}

void LayoutControl::CloseLayout()
{
	_layoutElements->Count0  DialogResult dr = MessageBox.Show(this, MessageStrings.LayoutSaveFirst, "MapWindow Print Layout", MessageBoxButtons.YesNo);
	drDialogResult->YesSaveLayout(true)
}

void LayoutControl::SaveLayout(bool promptSaveAs)
{
	std::string tempFilename = Filename;
	Filenamestd::string("")promptSaveAs  SaveFileDialog sfd = SaveFileDialog;
	sfd->Title = MessageStrings->LayoutSaveDialogTitle;
	sfd->Filter = std::string("MapWindow Layout File (*.mwl)|*.mwl");
	sfd->AddExtension = true;
	sfd->OverwritePrompt = true;
	sfd.ShowDialog(this)DialogResult->OK  tempFilename = sfd->FileName;
	return;
	SaveLayout(tempFilename)  Filename = tempFilename;
	ExceptionMessageBox.Show(MessageStrings.LayoutErrorSave + e.Message, "MapWindow Print Layout", MessageBoxButtons.OK, MessageBoxIcon.Error)
}

void LayoutControl::SaveLayout(const std::string& filename)
{
	XmlDocument layoutXmlDoc = XmlDocument;
	XmlElement root = layoutXmlDoc.CreateElement("MapWindowLayout");
	layoutXmlDoc.AppendChild(root)LayoutElement_layoutElements  XmlElement element = layoutXmlDoc.CreateElement("Element");
	element.SetAttribute("Name", le.Name)leLayoutBitmap  LayoutBitmap lb = leLayoutBitmap;
	XmlElement bitmap = layoutXmlDoc.CreateElement("Bitmap");
	bitmap.SetAttribute("Filename", lb.Filename)bitmap.SetAttribute("PreserveAspectRatio", lb.PreserveAspectRatio.ToString())bitmap.SetAttribute("Draft", lb.Draft.ToString())element.AppendChild(bitmap)leLayoutLegend  LayoutLegend ll = leLayoutLegend;
	XmlElement legend = layoutXmlDoc.CreateElement("Legend");
	legend.SetAttribute("TextHint", ll.TextHint.ToString())legend.SetAttribute("Color", TypeDescriptor.GetConverter(typeof(Color)).ConvertToInvariantString(ll.Color))legend.SetAttribute("Font", TypeDescriptor.GetConverter(typeof(Font)).ConvertToInvariantString(ll.Font))legend.SetAttribute("Map", _layoutElements.IndexOf(ll.Map).ToString())  std::string layerString = std::string("");
	ll->Layers  layerString = layerStringTypeDescriptor.GetConverter(typeof(int)).ConvertToInvariantString(i)std::string("|");
	legend.SetAttribute("Layers", layerString)legend.SetAttribute("NumColumns", TypeDescriptor.GetConverter(typeof(int)).ConvertToInvariantString(ll.NumColumns))element.AppendChild(legend)leLayoutMap  LayoutMap lm = leLayoutMap;
	XmlElement map = layoutXmlDoc.CreateElement("Map");
	map.SetAttribute("EnvelopeXmin", TypeDescriptor.GetConverter(typeof(double)).ConvertToInvariantString(lm.Envelope.Minimum.X))map.SetAttribute("EnvelopeYmin", TypeDescriptor.GetConverter(typeof(double)).ConvertToInvariantString(lm.Envelope.Minimum.Y))map.SetAttribute("EnvelopeXmax", TypeDescriptor.GetConverter(typeof(double)).ConvertToInvariantString(lm.Envelope.Maximum.X))map.SetAttribute("EnvelopeYmax", TypeDescriptor.GetConverter(typeof(double)).ConvertToInvariantString(lm.Envelope.Maximum.Y))element.AppendChild(map)leLayoutNorthArrow  LayoutNorthArrow na = leLayoutNorthArrow;
	XmlElement northArrow = layoutXmlDoc.CreateElement("NorthArrow");
	northArrow.SetAttribute("Color", TypeDescriptor.GetConverter(typeof(Color)).ConvertToInvariantString(na.Color))northArrow.SetAttribute("Style", na.NorthArrowStyle.ToString())northArrow.SetAttribute("Rotation", TypeDescriptor.GetConverter(typeof(float)).ConvertToInvariantString(na.Rotation))element.AppendChild(northArrow)leLayoutRectangle  LayoutRectangle lr = leLayoutRectangle;
	XmlElement rectangle = layoutXmlDoc.CreateElement("Rectangle");
	rectangle.SetAttribute("Color", TypeDescriptor.GetConverter(typeof(Color)).ConvertToInvariantString(lr.Color))rectangle.SetAttribute("BackColor", TypeDescriptor.GetConverter(typeof(Color)).ConvertToInvariantString(lr.BackColor))rectangle.SetAttribute("OutlineWidth", lr.OutlineWidth.ToString())element.AppendChild(rectangle)leLayoutScaleBar  LayoutScaleBar lsc = leLayoutScaleBar;
	XmlElement scaleBar = layoutXmlDoc.CreateElement("ScaleBar");
	scaleBar.SetAttribute("TextHint", lsc.TextHint.ToString())scaleBar.SetAttribute("Color", TypeDescriptor.GetConverter(typeof(Color)).ConvertToInvariantString(lsc.Color))scaleBar.SetAttribute("Font", TypeDescriptor.GetConverter(typeof(Font)).ConvertToInvariantString(lsc.Font))scaleBar.SetAttribute("BreakBeforeZero", lsc.BreakBeforeZero.ToString())scaleBar.SetAttribute("NumberOfBreaks", lsc.NumberOfBreaks.ToString())scaleBar.SetAttribute("Unit", lsc.Unit.ToString())scaleBar.SetAttribute("UnitText", lsc.UnitText)scaleBar.SetAttribute("Map", _layoutElements.IndexOf(lsc.Map).ToString())element.AppendChild(scaleBar)leLayoutText  LayoutText lt = leLayoutText;
	XmlElement layoutText = layoutXmlDoc.CreateElement("Text");
	layoutText.SetAttribute("TextHint", lt.TextHint.ToString())layoutText.SetAttribute("Color", TypeDescriptor.GetConverter(typeof(Color)).ConvertToInvariantString(lt.Color))layoutText.SetAttribute("Font", TypeDescriptor.GetConverter(typeof(Font)).ConvertToInvariantString(lt.Font))layoutText.SetAttribute("ContentAlignment", lt.ContentAlignment.ToString())layoutText.SetAttribute("Text", lt.Text)element.AppendChild(layoutText)element.SetAttribute("RectangleX", TypeDescriptor.GetConverter(typeof(float)).ConvertToInvariantString(le.Rectangle.X))element.SetAttribute("RectangleY", TypeDescriptor.GetConverter(typeof(float)).ConvertToInvariantString(le.Rectangle.Y))element.SetAttribute("RectangleWidth", TypeDescriptor.GetConverter(typeof(float)).ConvertToInvariantString(le.Rectangle.Width))element.SetAttribute("RectangleHeight", TypeDescriptor.GetConverter(typeof(float)).ConvertToInvariantString(le.Rectangle.Height))element.SetAttribute("ResizeStyle", le.ResizeStyle.ToString())root.AppendChild(element)layoutXmlDoc.Save(filename)
}

void LayoutControl::AddToLayout(const std::shared_ptr<LayoutElement>& le)
{
	std::string leName = le->Namestd::string(" 1");
	int32_t i = 2;
	_layoutElements.FindAll(delegate(LayoutElement o) { return (o.Name == leName); })->Count0  leName = le->Namestd::string(" ")i;
	i  le->Name = leName;
	_layoutElements.Insert(0, le)OnElementsChanged(null)  le->Invalidated = LeInvalidated;
	Invalidate(new Region(PaperToScreen(le.Rectangle)))
}

void LayoutControl::ShowChoosePrinterDialog()
{
	PrintDialog pd = PrintDialog;
	pd->PrinterSettings = _printerSettings;
	pd.ShowDialog()Invalidate()
}

void LayoutControl::ShowPageSetupDialog()
{
	PageSetupForm setupFrom = PageSetupForm_printerSettings;
	setupFrom.ShowDialog(this)Invalidate()
}

void LayoutControl::Print()
{
	PrintDocument pd = PrintDocument;
	pd->PrinterSettings = _printerSettings;
	pd->PrintPage = PrintPage;
	pd.Print()
}

void LayoutControl::RefreshElements()
{
	_suppressLEinvalidate = true;
	LayoutElement_layoutElementsle.RefreshElement()  _suppressLEinvalidate = false;
	Invalidate()
}

void LayoutControl::PrintPage(Object sender, const std::shared_ptr<PrintPageEventArgs>& e)
{
	LayoutElement le;
	int32_t i = LayoutElements->Count1;
	i0i  le = LayoutElementsi;
	e->Graphics->Clip = Regionle->Rectangle;
	le.Draw(e.Graphics, true)
}

void LayoutControl::ZoomIn()
{
	Zoom = Zoom0.1F;
}

void LayoutControl::ZoomOut()
{
	Zoom = Zoom0.1F;
}

void LayoutControl::ZoomFitToScreen()
{
	float xZoom = Width50PaperWidth96F100F;
	float yZoom = Height50PaperHeight96F100F;
	xZoomyZoom  _zoom = xZoom;
	_zoom = yZoom;
	CenterPaperOnPoint(new PointF(PaperWidth / 2F, PaperHeight / 2F))OnZoomChanged(null)
}

void LayoutControl::ZoomInMap(const std::shared_ptr<LayoutMap>& lm)
{
	double tenPerWidth = lm->Envelope->Maximum->Xlm->Envelope->Minimum->X20;
	double tenPerHeight = lm->Envelope->Maximum->Ylm->Envelope->Minimum->Y20;
	envl = GeometriesEnvelope;
	envl->Minimum->X = lm->Envelope->Minimum->XtenPerWidth;
	envl->Minimum->Y = lm->Envelope->Minimum->YtenPerHeight;
	envl->Maximum->X = lm->Envelope->Maximum->XtenPerWidth;
	envl->Maximum->Y = lm->Envelope->Maximum->YtenPerWidth;
	lm->Envelope = envl;
}

void LayoutControl::ZoomOutMap(const std::shared_ptr<LayoutMap>& lm)
{
	double tenPerWidth = lm->Envelope->Maximum->Xlm->Envelope->Minimum->X20;
	double tenPerHeight = lm->Envelope->Maximum->Ylm->Envelope->Minimum->Y20;
	envl = GeometriesEnvelope;
	envl->Minimum->X = lm->Envelope->Minimum->XtenPerWidth;
	envl->Minimum->Y = lm->Envelope->Minimum->YtenPerHeight;
	envl->Maximum->X = lm->Envelope->Maximum->XtenPerWidth;
	envl->Maximum->Y = lm->Envelope->Maximum->YtenPerWidth;
	lm->Envelope = envl;
}

void LayoutControl::ZoomFullExtentMap(const std::shared_ptr<LayoutMap>& lm)
{
	lm.ZoomToFullExtent()
}

void LayoutControl::ZoomFullViewExtentMap(const std::shared_ptr<LayoutMap>& lm)
{
	lm.ZoomViewExtent()
}

void LayoutControl::PanMap(const std::shared_ptr<LayoutMap>& lm, float x, float y)
{
	RectangleF mapOnScreen = PaperToScreen(lm.Rectangle);
	lm.PanMap((lm.Envelope.Width / mapOnScreen.Width) * x, (lm.Envelope.Height / mapOnScreen.Height) * -y)
}

void LayoutControl::DeleteSelected()
{
	LayoutElement_selectedLayoutElements.ToArray()RemoveFromLayout(le)Invalidate()OnSelectionChanged(null)
}

void LayoutControl::InvertSelection()
{
	std::vector<std::shared_ptr<LayoutElement>> unselected = _layoutElements.FindAll(delegate(LayoutElement o) { return (_selectedLayoutElements.Contains(o) == false); });
	_selectedLayoutElements.Clear()_selectedLayoutElements.InsertRange(0, unselected)OnSelectionChanged(null)Invalidate()
}

void LayoutControl::MoveSelectionUp()
{
	_selectedLayoutElements->Count1  return;
	int32_t index = _layoutElements->Count1;
	LayoutElement_selectedLayoutElementsindex_layoutElements.IndexOf(le)  index = _layoutElements.IndexOf(le);
	index0  return;
	LayoutElement_selectedLayoutElements  index = _layoutElements.IndexOf(le);
	_layoutElements.Remove(le)_layoutElements.Insert(index - 1, le)OnSelectionChanged(null)Invalidate()
}

void LayoutControl::MoveSelectionDown()
{
	_selectedLayoutElements->Count1  return;
	int32_t index = 0;
	std::vector<int32_t> indexArray = _selectedLayoutElements->Count;
	int32_t i = 0;
	i_selectedLayoutElements->Counti  indexArrayi = _layoutElements.IndexOf(_selectedLayoutElements[i]);
	indexindexArrayi  index = indexArrayi;
	index_layoutElements->Count1  return;
	int32_t i = 0;
	i_selectedLayoutElements->Counti_layoutElements.Remove(_selectedLayoutElements[i])  int32_t i = 0;
	i_selectedLayoutElements->Counti_layoutElements.Insert(indexArray[i] + 1, _selectedLayoutElements[i])OnSelectionChanged(null)Invalidate()
}

void LayoutControl::SelectAll()
{
	_selectedLayoutElements.Clear()_selectedLayoutElements.InsertRange(0, _layoutElements)OnSelectionChanged(null)Invalidate()
}

void LayoutControl::AddElementWithMouse(const std::shared_ptr<LayoutElement>& le)
{
	_elementToAddWithMouse = le;
	ClearSelection()  _mouseMode = MouseMode->StartInsertNewElement;
	Cursor = Cursors->Cross;
}

LayoutElement LayoutControl::CreateMapElement()
{
	LayoutElement  return LayoutMap_mapControl;
}

LayoutElement LayoutControl::CreateLegendElement()
{
	LayoutElement  return LayoutLegend;
}

LayoutElement LayoutControl::CreateScaleBarElement()
{
	LayoutElement  return LayoutScaleBar;
}

void LayoutControl::ConvertSelectedToBitmap()
{
	LayoutElement_selectedLayoutElements.ToArray()leLayoutBitmap  SaveFileDialog sfd = SaveFileDialog;
	sfd->FileName = le->Name;
	sfd->Filter = std::string("Portable Network Graphics (*.png)|*.png|Joint Photographic Experts Group (*.jpg)|*.jpg|Microsoft Bitmap (*.bmp)|*.bmp|Graphics Interchange Format (*.gif)|*.gif|Tagged Image File (*.tif)|*.tif");
	sfd->FilterIndex = 1;
	sfd->AddExtension = true;
	sfd.ShowDialog(this)DialogResult->Cancel  return;
	ConvertElementToBitmap(le, sfd.FileName)
}

void LayoutControl::ConvertElementToBitmap(const std::shared_ptr<LayoutElement>& le, const std::string& filename)
{
	leLayoutBitmap  return;
	Bitmap temp = BitmapConvert.ToInt32(le.Size.Width * 3)Convert.ToInt32(le.Size.Height * 3)System->Drawing->Imaging->PixelFormat->Format32bppArgb;
	temp.SetResolution(96, 96)temp.MakeTransparent()  Graphics g = Graphics.FromImage(temp);
	g->PageUnit = GraphicsUnit->Pixel;
	g.ScaleTransform(300F / 100F, 300F / 100F)g.TranslateTransform(-le.LocationF.X, -le.LocationF.Y)le.Draw(g, true)g.Dispose()temp.SetResolution(300, 300)temp.Save(filename)temp.Dispose()  LayoutBitmap newLb = LayoutBitmap;
	newLb->Rectangle = le->Rectangle;
	newLb->Name = le->Name;
	newLb->Filename = filename;
	_layoutElements.Insert(_layoutElements.IndexOf(le), newLb)_layoutElements.Remove(le)_selectedLayoutElements.Insert(_selectedLayoutElements.IndexOf(le), newLb)_selectedLayoutElements.Remove(le)OnSelectionChanged(null)Invalidate()
}

void LayoutControl::AlignElements(const std::vector<std::shared_ptr<LayoutElement>>& elements, const std::shared_ptr<Alignments>& side, bool margin)
{
	side
}

void LayoutControl::MatchElementsSize(const std::vector<std::shared_ptr<LayoutElement>>& elements, const std::shared_ptr<Fit>& axis, bool margin)
{
	axisFit->Widthmargin  float newWidth = PaperWidth_printerSettings->DefaultPageSettings->Margins->Left_printerSettings->DefaultPageSettings->Margins->Right;
	LayoutElementelements  le->Size = SizeFnewWidthle->Size->Height;
	float newWidth = 0;
	LayoutElementelementsle->Size->WidthnewWidth  newWidth = le->Size->Width;
	LayoutElementelements  le->Size = SizeFnewWidthle->Size->Height;
	margin  float newHeight = PaperHeight_printerSettings->DefaultPageSettings->Margins->Top_printerSettings->DefaultPageSettings->Margins->Bottom;
	LayoutElementelements  le->Size = SizeFle->Size->WidthnewHeight;
	float newHeight = 0;
	LayoutElementelementsle->Size->HeightnewHeight  newHeight = le->Size->Height;
	LayoutElementelements  le->Size = SizeFle->Size->WidthnewHeight;
}

PointF LayoutControl::ScreenToPaper(const std::shared_ptr<PointF>& screen)
{
	PointF  return ScreenToPaper(screen.X, screen.Y);
}

PointF LayoutControl::ScreenToPaper(float screenX, float screenY)
{
	PointF  float paperX = screenX_paperLocation->X_zoom96F100F;
	float paperY = screenY_paperLocation->Y_zoom96F100F;
	return PointFpaperXpaperY;
}

RectangleF LayoutControl::ScreenToPaper(const std::shared_ptr<RectangleF>& screen)
{
	RectangleF  return ScreenToPaper(screen.X, screen.Y, screen.Width, screen.Height);
}

RectangleF LayoutControl::ScreenToPaper(float screenX, float screenY, float screenW, float screenH)
{
	RectangleF  PointF paperTL = ScreenToPaper(screenX, screenY);
	PointF paperBR = ScreenToPaper(screenX + screenW, screenY + screenH);
	return RectangleFpaperTL->XpaperTL->YpaperBR->XpaperTL->XpaperBR->YpaperTL->Y;
}

PointF LayoutControl::PaperToScreen(const std::shared_ptr<PointF>& paper)
{
	PointF  return PaperToScreen(paper.X, paper.Y);
}

PointF LayoutControl::PaperToScreen(float paperX, float paperY)
{
	PointF  float screenX = paperX100F96F_zoom_paperLocation->X;
	float screenY = paperY100F96F_zoom_paperLocation->Y;
	return PointFscreenXscreenY;
}

RectangleF LayoutControl::PaperToScreen(const std::shared_ptr<RectangleF>& paper)
{
	RectangleF  return PaperToScreen(paper.X, paper.Y, paper.Width, paper.Height);
}

RectangleF LayoutControl::PaperToScreen(float paperX, float paperY, float paperW, float paperH)
{
	RectangleF  PointF screenTL = PaperToScreen(paperX, paperY);
	PointF screenBR = PaperToScreen(paperX + paperW, paperY + paperH);
	return RectangleFscreenTL->XscreenTL->YscreenBR->XscreenTL->XscreenBR->YscreenTL->Y;
}

void LayoutControl::CenterPaperOnPoint(const std::shared_ptr<PointF>& centerPoint)
{
	PointF paperCenterOnScreen = PaperToScreen(centerPoint);
	float diffX = paperCenterOnScreen->XWidth_vScrollBar->Width42F;
	float diffY = paperCenterOnScreen->YHeight_hScrollBar->Height42F;
	_paperLocation->X = _paperLocation->XdiffX;
	_paperLocation->Y = _paperLocation->YdiffY;
	UpdateScrollBars()Invalidate()
}

void LayoutControl::UpdateScrollBars()
{
	RectangleF papVisRect = ScreenToPaper(0F, 0F, Width, Height);
	_hScrollBar->Minimum = Convert.ToInt32(PaperWidth * 96 / 100.0 * _zoom);
	_hScrollBar->Maximum = Convert.ToInt32(PaperWidth * 96 / 100.0 * _zoom)Convert.ToInt32(papVisRect.Width)2;
	_hScrollBar->LargeChange = Convert.ToInt32(papVisRect.Width)2;
	Convert.ToInt32(papVisRect.X / 2)_hScrollBar->Minimum  _hScrollBar->Value = _hScrollBar->Minimum;
	Convert.ToInt32(papVisRect.X / 2)_hScrollBar->Maximum_hScrollBar->LargeChange  _hScrollBar->Value = _hScrollBar->Maximum_hScrollBar->LargeChange;
	_hScrollBar->Value = Convert.ToInt32(papVisRect.X / 2);
	_vScrollBar->Minimum = Convert.ToInt32(PaperHeight * 96 / 100.0 * _zoom);
	_vScrollBar->Maximum = Convert.ToInt32(PaperHeight * 96 / 100.0 * _zoom)Convert.ToInt32(papVisRect.Height)2;
	_vScrollBar->LargeChange = Convert.ToInt32(papVisRect.Height)2;
	Convert.ToInt32(papVisRect.Y / 2)_vScrollBar->Minimum  _vScrollBar->Value = _vScrollBar->Minimum;
	Convert.ToInt32(papVisRect.Y / 2)_vScrollBar->Maximum_vScrollBar->LargeChange  _vScrollBar->Value = _vScrollBar->Maximum_vScrollBar->LargeChange;
	_vScrollBar->Value = Convert.ToInt32(papVisRect.Y / 2);
}

Edge LayoutControl::IntersectElementEdge(const std::shared_ptr<RectangleF>& screen, const std::shared_ptr<PointF>& pt, float limit)
{
	Edge  RectangleF ptRect = RectangleFpt->Xlimitpt->Ylimit2Flimit2Flimit;
	pt->Xscreen->Xlimitpt->Xscreen->Xlimitpt->Yscreen->Ylimitpt->Yscreen->Ylimit  return Edge->TopLeft;
	pt->Xscreen->Xscreen->Widthlimitpt->Xscreen->Xscreen->Widthlimitpt->Yscreen->Ylimitpt->Yscreen->Ylimit  return Edge->TopRight;
	pt->Xscreen->Xscreen->Widthlimitpt->Xscreen->Xscreen->Widthlimitpt->Yscreen->Yscreen->Heightlimitpt->Yscreen->Yscreen->Heightlimit  return Edge->BottomRight;
	pt->Xscreen->Xlimitpt->Xscreen->Xlimitpt->Yscreen->Yscreen->Heightlimitpt->Yscreen->Yscreen->Heightlimit  return Edge->BottomLeft;
	ptRect.IntersectsWith(new RectangleF(screen.X, screen.Y, screen.Width, 1F))  return Edge->Top;
	ptRect.IntersectsWith(new RectangleF(screen.X, screen.Y, 1F, screen.Height))  return Edge->Left;
	ptRect.IntersectsWith(new RectangleF(screen.X, screen.Y + screen.Height, screen.Width, 1F))  return Edge->Bottom;
	ptRect.IntersectsWith(new RectangleF(screen.X + screen.Width, screen.Y, 1F, screen.Height))  return Edge->Right;
	return Edge->None;
}

void LayoutControl::OnPaint(const std::shared_ptr<PaintEventArgs>& e)
{
	e->ClipRectangle->Width0e->ClipRectangle->Height0  return;
	Cursor oldCursor = Cursor;
	Rectangle invalRect = Rectangle.Inflate(e.ClipRectangle, 5, 5);
	invalRect->X0  invalRect->X = 0;
	invalRect->Y0  invalRect->Y = 0;
	Bitmap tempBuffer = BitmapinvalRect->WidthinvalRect->HeightSystem->Drawing->Imaging->PixelFormat->Format24bppRgb;
	Graphics graph = Graphics.FromImage(tempBuffer);
	graph.TranslateTransform(-invalRect.X, -invalRect.Y)  graph->SmoothingMode = _drawingQuality;
	graph.FillRectangle(Brushes.DarkGray, invalRect)  Stopwatch sw = Stopwatch;
	sw.Start()  RectangleF paperRect = PaperToScreen(0F, 0F, PaperWidth, PaperHeight);
	graph.FillRectangle(Brushes.White, paperRect.X, paperRect.Y, paperRect.Width, paperRect.Height)graph.DrawRectangle(Pens.Black, paperRect.X, paperRect.Y, paperRect.Width, paperRect.Height)_showMargin  paperRect = PaperToScreen(_printerSettings.DefaultPageSettings.Margins.Left, _printerSettings.DefaultPageSettings.Margins.Top,
		(PaperWidth - _printerSettings.DefaultPageSettings.Margins.Left - _printerSettings.DefaultPageSettings.Margins.Right),
		(PaperHeight - _printerSettings.DefaultPageSettings.Margins.Top - _printerSettings.DefaultPageSettings.Margins.Bottom));
	graph.DrawRectangle(Pens.LightGray, paperRect.X, paperRect.Y, paperRect.Width, paperRect.Height)sw.Stop()Debug.WriteLine("Time to draw paper: " + sw.ElapsedMilliseconds)  Region oldClip = graph->Clip;
	LayoutElement le;
	int32_t i = LayoutElements->Count1;
	i0i  le = LayoutElementsi;
	_mouseModeMouseMode->PanMap_selectedLayoutElements.Contains(le)leLayoutMap_selectedLayoutElements->Count1graph.TranslateTransform(_paperLocation.X + _mouseBox.Width, _paperLocation.Y + _mouseBox.Height)graph.ScaleTransform(96F / 100F * _zoom, 96F / 100F * _zoom)  graph->Clip = Regionle->Rectangle;
	le.Draw(graph, false)graph.ResetTransform()graph.TranslateTransform(-invalRect.X, -invalRect.Y)  graph->Clip = oldClip;
	_selectedLayoutElements.Contains(LayoutElements[i])_resizeTempBitmapnull  RectangleF papRect = PaperToScreen(_selectedLayoutElements[0].Rectangle);
	Rectangle clipRect = RectangleConvert.ToInt32(papRect.X)Convert.ToInt32(papRect.Y)Convert.ToInt32(papRect.Width)Convert.ToInt32(papRect.Height);
	_selectedLayoutElements0->ResizeStyleResizeStyle->StretchToFitgraph.DrawImage(_resizeTempBitmap, clipRect)_selectedLayoutElements0->ResizeStyleResizeStyle->NoScaling  graph->Clip = RegionclipRect;
	graph.DrawImageUnscaled(_resizeTempBitmap, clipRect)  graph->Clip = oldClip;
	graph.TranslateTransform(_paperLocation.X, _paperLocation.Y)graph.ScaleTransform(96F / 100F * _zoom, 96F / 100F * _zoom)  graph->Clip = Regionle->Rectangle;
	le.Draw(graph, false)graph.ResetTransform()graph.TranslateTransform(-invalRect.X, -invalRect.Y)  graph->Clip = oldClip;
	Pen selectionPen = PenColor->Black1F;
	selectionPen->DashPattern = 2.0F1.0F;
	selectionPen->DashCap = DashCap->Round;
	LayoutElement_selectedLayoutElements  RectangleF leRect = PaperToScreen(layoutEl.Rectangle);
	graph.DrawRectangle(selectionPen, Convert.ToInt32(leRect.X), Convert.ToInt32(leRect.Y), Convert.ToInt32(leRect.Width), Convert.ToInt32(leRect.Height))_mouseModeMouseMode->CreateSelection_mouseModeMouseMode->InsertNewElement  Color boxColor;
	_mouseModeMouseMode->CreateSelection  boxColor = SystemColors->Highlight;
	boxColor = Color->Orange;
	Pen outlinePen = PenboxColor;
	SolidBrush highlightBrush = SolidBrushColor.FromArgb(30, boxColor);
	graph.FillRectangle(highlightBrush, _mouseBox.X, _mouseBox.Y, _mouseBox.Width - 1, _mouseBox.Height - 1)graph.DrawRectangle(outlinePen, _mouseBox.X, _mouseBox.Y, _mouseBox.Width - 1, _mouseBox.Height - 1)highlightBrush.Dispose()  e->Graphics->SmoothingMode = _drawingQuality;
	e.Graphics.DrawImage(tempBuffer, invalRect, new RectangleF(0f, 0f, invalRect.Width, invalRect.Height), GraphicsUnit.Pixel)tempBuffer.Dispose()graph.Dispose()  Cursor = oldCursor;
}

void LayoutControl::OnPaintBackground(const std::shared_ptr<PaintEventArgs>& e)
{
}

void LayoutControl::LeInvalidated(Object sender, const std::shared_ptr<EventArgs>& e)
{
	_suppressLEinvalidate  return;
	Invalidate()
}

void LayoutControl::LayoutControl_Resize(Object sender, const std::shared_ptr<EventArgs>& e)
{
	PointF paperTLPixel = PaperToScreen(new PointF(0, 0));
	PointF paperBRPixel = PaperToScreen(new PointF(PaperWidth, PaperHeight));
	SizeF paperSizeScreen = SizeFpaperBRPixel->XpaperTLPixel->XpaperBRPixel->YpaperTLPixel->Y;
	paperSizeScreen->WidthWidth_vScrollBar->Width4  _paperLocation->X = Width_vScrollBar->Width4paperSizeScreen->Width2F;
	_paperLocation->X = 0;
	paperSizeScreen->HeightHeight_hScrollBar->Height4  _paperLocation->Y = Height_hScrollBar->Height4paperSizeScreen->Height2F;
	_paperLocation->Y = 0;
	UpdateScrollBars()Invalidate()
}

void LayoutControl::vScrollBar_Scroll(Object sender, const std::shared_ptr<ScrollEventArgs>& e)
{
	_paperLocation->Y = _paperLocation->Ye->OldValuee->NewValue;
	Invalidate()
}

void LayoutControl::hScrollBar_Scroll(Object sender, const std::shared_ptr<ScrollEventArgs>& e)
{
	_paperLocation->X = _paperLocation->Xe->OldValuee->NewValue;
	Invalidate()
}

void LayoutControl::LayoutControl_KeyUp(Object sender, const std::shared_ptr<KeyEventArgs>& e)
{
	e->KeyCode
}

void LayoutControl::LayoutControl_MouseDown(Object sender, const std::shared_ptr<MouseEventArgs>& e)
{
	_mouseStartPoint = PointFe->Xe->Y;
	_lastMousePoint = PointFe->Xe->Y;
	PointF mousePointPaper = ScreenToPaper(_mouseStartPoint);
	e->ButtonMouseButtons->Left_mouseModee->ButtonMouseButtons->Right_mouseMode
}

void LayoutControl::LayoutControl_MouseUp(Object sender, const std::shared_ptr<MouseEventArgs>& e)
{
	e->ButtonMouseButtons->Left_mouseModee->ButtonMouseButtons->Right_mouseMode
}

void LayoutControl::LayoutControl_MouseMove(Object sender, const std::shared_ptr<MouseEventArgs>& e)
{
	float deltaX = _lastMousePoint->Xe->X;
	float deltaY = _lastMousePoint->Ye->Y;
	_lastMousePoint = e->Location;
	_mouseMode
}

void LayoutControl::OnFilenameChanged(const std::shared_ptr<EventArgs>& e)
{
	FilenameChangednullFilenameChanged(this, e)
}

void LayoutControl::OnZoomChanged(const std::shared_ptr<EventArgs>& e)
{
	ZoomChangednullZoomChanged(this, e)
}

void LayoutControl::OnSelectionChanged(const std::shared_ptr<EventArgs>& e)
{
	_layoutMapToolStripnull_selectedLayoutElements->Count1_selectedLayoutElements0LayoutMap  _layoutMapToolStrip->Enabled = true;
	_layoutMapToolStrip->Enabled = false;
	_mouseModeMouseMode->StartPanMap_mouseModeMouseMode->PanMap  _mouseMode = MouseMode->Default;
	SelectionChangednullSelectionChanged(this, e)
}

void LayoutControl::OnElementsChanged(const std::shared_ptr<EventArgs>& e)
{
	ElementsChangednullElementsChanged(this, e)
}

void LayoutControl::cMnuMoveUp_Click(Object sender, const std::shared_ptr<EventArgs>& e)
{
	MoveSelectionUp()
}

void LayoutControl::cMnuMoveDown_Click(Object sender, const std::shared_ptr<EventArgs>& e)
{
	MoveSelectionDown()
}

void LayoutControl::cMnuDelete_Click(Object sender, const std::shared_ptr<EventArgs>& e)
{
	DeleteSelected()
}

void LayoutControl::cMnuSelLeft_Click(Object sender, const std::shared_ptr<EventArgs>& e)
{
	AlignElements(_selectedLayoutElements, Alignments.Left, false)
}

void LayoutControl::cMnuSelRight_Click(Object sender, const std::shared_ptr<EventArgs>& e)
{
	AlignElements(_selectedLayoutElements, Alignments.Right, false)
}

void LayoutControl::cMnuMargLeft_Click(Object sender, const std::shared_ptr<EventArgs>& e)
{
	AlignElements(_selectedLayoutElements, Alignments.Left, true)
}

void LayoutControl::cMnuMargRight_Click(Object sender, const std::shared_ptr<EventArgs>& e)
{
	AlignElements(_selectedLayoutElements, Alignments.Right, true)
}

void LayoutControl::cMnuMargTop_Click(Object sender, const std::shared_ptr<EventArgs>& e)
{
	AlignElements(_selectedLayoutElements, Alignments.Top, true)
}

void LayoutControl::cMnuMargBottom_Click(Object sender, const std::shared_ptr<EventArgs>& e)
{
	AlignElements(_selectedLayoutElements, Alignments.Bottom, true)
}

void LayoutControl::cMnuSelTop_Click(Object sender, const std::shared_ptr<EventArgs>& e)
{
	AlignElements(_selectedLayoutElements, Alignments.Top, false)
}

void LayoutControl::cMnuSelBottom_Click(Object sender, const std::shared_ptr<EventArgs>& e)
{
	AlignElements(_selectedLayoutElements, Alignments.Bottom, false)
}

void LayoutControl::cMnuSelHor_Click(Object sender, const std::shared_ptr<EventArgs>& e)
{
	AlignElements(_selectedLayoutElements, Alignments.Horizontal, false)
}

void LayoutControl::cMnuSelVert_Click(Object sender, const std::shared_ptr<EventArgs>& e)
{
	AlignElements(_selectedLayoutElements, Alignments.Vertical, false)
}

void LayoutControl::cMnuMargHor_Click(Object sender, const std::shared_ptr<EventArgs>& e)
{
	AlignElements(_selectedLayoutElements, Alignments.Horizontal, true)
}

void LayoutControl::cMnuMargVert_Click(Object sender, const std::shared_ptr<EventArgs>& e)
{
	AlignElements(_selectedLayoutElements, Alignments.Vertical, true)
}

void LayoutControl::cMnuSelWidth_Click(Object sender, const std::shared_ptr<EventArgs>& e)
{
	MatchElementsSize(_selectedLayoutElements, Fit.Width, false)AlignElements(_selectedLayoutElements, Alignments.Horizontal, false)
}

void LayoutControl::cMnuSelHeight_Click(Object sender, const std::shared_ptr<EventArgs>& e)
{
	MatchElementsSize(_selectedLayoutElements, Fit.Height, false)AlignElements(_selectedLayoutElements, Alignments.Vertical, false)
}

void LayoutControl::cMnuMargWidth_Click(Object sender, const std::shared_ptr<EventArgs>& e)
{
	MatchElementsSize(_selectedLayoutElements, Fit.Width, true)AlignElements(_selectedLayoutElements, Alignments.Horizontal, true)
}

void LayoutControl::cMnuMargHeight_Click(Object sender, const std::shared_ptr<EventArgs>& e)
{
	MatchElementsSize(_selectedLayoutElements, Fit.Height, true)AlignElements(_selectedLayoutElements, Alignments.Vertical, true)
}

components = null;
void LayoutControl::Dispose(bool disposing)
{
	disposingcomponentsnullcomponents.Dispose()base.Dispose(disposing)
}

void LayoutControl::InitializeComponent()
{
	->_hScrollBarPanel = SystemWindowsFormsPanel;
	->_hScrollBar = SystemWindowsFormsHScrollBar;
	->_vScrollBar = SystemWindowsFormsVScrollBar;
	->_contextMenuRight = SystemWindowsFormsContextMenu;
	->_cMnuMoveUp = SystemWindowsFormsMenuItem;
	->_cMnuMoveDown = SystemWindowsFormsMenuItem;
	->_menuItem2 = SystemWindowsFormsMenuItem;
	->_cMnuSelAli = SystemWindowsFormsMenuItem;
	->_cMnuSelLeft = SystemWindowsFormsMenuItem;
	->_cMnuSelRight = SystemWindowsFormsMenuItem;
	->_cMnuSelTop = SystemWindowsFormsMenuItem;
	->_cMnuSelBottom = SystemWindowsFormsMenuItem;
	->_cMnuSelHor = SystemWindowsFormsMenuItem;
	->_cMnuSelVert = SystemWindowsFormsMenuItem;
	->_cMnuMarAli = SystemWindowsFormsMenuItem;
	->_cMnuMargLeft = SystemWindowsFormsMenuItem;
	->_cMnuMargRight = SystemWindowsFormsMenuItem;
	->_cMnuMargTop = SystemWindowsFormsMenuItem;
	->_cMnuMargBottom = SystemWindowsFormsMenuItem;
	->_cMnuMargHor = SystemWindowsFormsMenuItem;
	->_cMnuMargVert = SystemWindowsFormsMenuItem;
	->_menuItem19 = SystemWindowsFormsMenuItem;
	->_cMnuSelFit = SystemWindowsFormsMenuItem;
	->_cMnuSelWidth = SystemWindowsFormsMenuItem;
	->_cMnuSelHeight = SystemWindowsFormsMenuItem;
	->_cMnuMarFit = SystemWindowsFormsMenuItem;
	->_cMnuMargWidth = SystemWindowsFormsMenuItem;
	->_cMnuMargHeight = SystemWindowsFormsMenuItem;
	->_menuItem4 = SystemWindowsFormsMenuItem;
	->_cMnuDelete = SystemWindowsFormsMenuItem;
	this._hScrollBarPanel.SuspendLayout()this.SuspendLayout()this._hScrollBarPanel.Controls.Add(this._hScrollBar)->_hScrollBarPanel->Dock = System->Windows->Forms->DockStyle->Bottom;
	->_hScrollBarPanel->Location = SystemDrawingPoint0394;
	->_hScrollBarPanel->Name = std::string("_hScrollBarPanel");
	->_hScrollBarPanel->Size = SystemDrawingSize42416;
	->_hScrollBarPanel->TabIndex = 0;
	->_hScrollBar->Anchor = SystemWindowsFormsAnchorStylesSystem->Windows->Forms->AnchorStyles->TopSystem->Windows->Forms->AnchorStyles->BottomSystem->Windows->Forms->AnchorStyles->LeftSystem->Windows->Forms->AnchorStyles->Right;
	->_hScrollBar->Location = SystemDrawingPoint00;
	->_hScrollBar->Name = std::string("_hScrollBar");
	->_hScrollBar->Size = SystemDrawingSize40816;
	->_hScrollBar->TabIndex = 0;
	->_hScrollBar->Scroll = SystemWindowsFormsScrollEventHandler->hScrollBar_Scroll;
	->_vScrollBar->Dock = System->Windows->Forms->DockStyle->Right;
	->_vScrollBar->Location = SystemDrawingPoint4080;
	->_vScrollBar->Name = std::string("_vScrollBar");
	->_vScrollBar->Size = SystemDrawingSize16394;
	->_vScrollBar->TabIndex = 1;
	->_vScrollBar->Scroll = SystemWindowsFormsScrollEventHandler->vScrollBar_Scroll;
	this._contextMenuRight.MenuItems.AddRange(new System.Windows.Forms.MenuItem[]{
		this._cMnuMoveUp,
		this._cMnuMoveDown,
		this._menuItem2,
		this._cMnuSelAli,
		this._cMnuMarAli,
		this._menuItem19,
		this._cMnuSelFit,
		this._cMnuMarFit,
		this._menuItem4,
		this._cMnuDelete })->_cMnuMoveUp->Index = 0;
	->_cMnuMoveUp->Text = globalMapWindow->MessageStrings->LayoutMenuStripSelectMoveUp;
	->_cMnuMoveUp->Click = SystemEventHandler->cMnuMoveUp_Click;
	->_cMnuMoveDown->Index = 1;
	->_cMnuMoveDown->Text = globalMapWindow->MessageStrings->LayoutMenuStripSelectMoveDown;
	->_cMnuMoveDown->Click = SystemEventHandler->cMnuMoveDown_Click;
	->_menuItem2->Index = 2;
	->_menuItem2->Text = std::string("-");
	->_cMnuSelAli->Index = 3;
	this._cMnuSelAli.MenuItems.AddRange(new System.Windows.Forms.MenuItem[]{
		this._cMnuSelLeft,
		this._cMnuSelRight,
		this._cMnuSelTop,
		this._cMnuSelBottom,
		this._cMnuSelHor,
		this._cMnuSelVert })->_cMnuSelAli->Text = globalMapWindow->MessageStrings->LayoutCmnuSelectionAlignment;
	->_cMnuSelLeft->Index = 0;
	->_cMnuSelLeft->Text = globalMapWindow->MessageStrings->LayoutCmnuLeft;
	->_cMnuSelLeft->Click = SystemEventHandler->cMnuSelLeft_Click;
	->_cMnuSelRight->Index = 1;
	->_cMnuSelRight->Text = globalMapWindow->MessageStrings->LayoutCmnuRight;
	->_cMnuSelRight->Click = SystemEventHandler->cMnuSelRight_Click;
	->_cMnuSelTop->Index = 2;
	->_cMnuSelTop->Text = globalMapWindow->MessageStrings->LayoutCmnuTop;
	->_cMnuSelTop->Click = SystemEventHandler->cMnuSelTop_Click;
	->_cMnuSelBottom->Index = 3;
	->_cMnuSelBottom->Text = globalMapWindow->MessageStrings->LayoutCmnuBottom;
	->_cMnuSelBottom->Click = SystemEventHandler->cMnuSelBottom_Click;
	->_cMnuSelHor->Index = 4;
	->_cMnuSelHor->Text = globalMapWindow->MessageStrings->LayoutCmnuHor;
	->_cMnuSelHor->Click = SystemEventHandler->cMnuSelHor_Click;
	->_cMnuSelVert->Index = 5;
	->_cMnuSelVert->Text = globalMapWindow->MessageStrings->LayoutCmnuVert;
	->_cMnuSelVert->Click = SystemEventHandler->cMnuSelVert_Click;
	->_cMnuMarAli->Index = 4;
	this._cMnuMarAli.MenuItems.AddRange(new System.Windows.Forms.MenuItem[]{
		this._cMnuMargLeft,
		this._cMnuMargRight,
		this._cMnuMargTop,
		this._cMnuMargBottom,
		this._cMnuMargHor,
		this._cMnuMargVert })->_cMnuMarAli->Text = globalMapWindow->MessageStrings->LayoutCmnuMargAlign;
	->_cMnuMargLeft->Index = 0;
	->_cMnuMargLeft->Text = globalMapWindow->MessageStrings->LayoutCmnuLeft;
	->_cMnuMargLeft->Click = SystemEventHandler->cMnuMargLeft_Click;
	->_cMnuMargRight->Index = 1;
	->_cMnuMargRight->Text = globalMapWindow->MessageStrings->LayoutCmnuRight;
	->_cMnuMargRight->Click = SystemEventHandler->cMnuMargRight_Click;
	->_cMnuMargTop->Index = 2;
	->_cMnuMargTop->Text = globalMapWindow->MessageStrings->LayoutCmnuTop;
	->_cMnuMargTop->Click = SystemEventHandler->cMnuMargTop_Click;
	->_cMnuMargBottom->Index = 3;
	->_cMnuMargBottom->Text = globalMapWindow->MessageStrings->LayoutCmnuBottom;
	->_cMnuMargBottom->Click = SystemEventHandler->cMnuMargBottom_Click;
	->_cMnuMargHor->Index = 4;
	->_cMnuMargHor->Text = globalMapWindow->MessageStrings->LayoutCmnuHor;
	->_cMnuMargHor->Click = SystemEventHandler->cMnuMargHor_Click;
	->_cMnuMargVert->Index = 5;
	->_cMnuMargVert->Text = globalMapWindow->MessageStrings->LayoutCmnuVert;
	->_cMnuMargVert->Click = SystemEventHandler->cMnuMargVert_Click;
	->_menuItem19->Index = 5;
	->_menuItem19->Text = std::string("-");
	->_cMnuSelFit->Index = 6;
	this._cMnuSelFit.MenuItems.AddRange(new System.Windows.Forms.MenuItem[]{
		this._cMnuSelWidth,
		this._cMnuSelHeight })->_cMnuSelFit->Text = globalMapWindow->MessageStrings->LayoutCmnuSelectionFit;
	->_cMnuSelWidth->Index = 0;
	->_cMnuSelWidth->Text = globalMapWindow->MessageStrings->LayoutCmnuWidth;
	->_cMnuSelWidth->Click = SystemEventHandler->cMnuSelWidth_Click;
	->_cMnuSelHeight->Index = 1;
	->_cMnuSelHeight->Text = globalMapWindow->MessageStrings->LayoutCmnuHeight;
	->_cMnuSelHeight->Click = SystemEventHandler->cMnuSelHeight_Click;
	->_cMnuMarFit->Index = 7;
	this._cMnuMarFit.MenuItems.AddRange(new System.Windows.Forms.MenuItem[]{
		this._cMnuMargWidth,
		this._cMnuMargHeight })->_cMnuMarFit->Text = globalMapWindow->MessageStrings->LayoutCmnuMarginFit;
	->_cMnuMargWidth->Index = 0;
	->_cMnuMargWidth->Text = globalMapWindow->MessageStrings->LayoutCmnuWidth;
	->_cMnuMargWidth->Click = SystemEventHandler->cMnuMargWidth_Click;
	->_cMnuMargHeight->Index = 1;
	->_cMnuMargHeight->Text = globalMapWindow->MessageStrings->LayoutCmnuHeight;
	->_cMnuMargHeight->Click = SystemEventHandler->cMnuMargHeight_Click;
	->_menuItem4->Index = 8;
	->_menuItem4->Text = std::string("-");
	->_cMnuDelete->Index = 9;
	->_cMnuDelete->Text = globalMapWindow->MessageStrings->LayoutMenuStripSelectDelete;
	->_cMnuDelete->Click = SystemEventHandler->cMnuDelete_Click;
	->AutoScaleDimensions = SystemDrawingSizeF6F13F;
	->AutoScaleMode = System->Windows->Forms->AutoScaleMode->Font;
	this.Controls.Add(this._vScrollBar)this.Controls.Add(this._hScrollBarPanel)->Name = std::string("LayoutControl");
	->Size = SystemDrawingSize424410;
	->MouseMove = SystemWindowsFormsMouseEventHandler->LayoutControl_MouseMove;
	->KeyUp = SystemWindowsFormsKeyEventHandler->LayoutControl_KeyUp;
	->MouseDown = SystemWindowsFormsMouseEventHandler->LayoutControl_MouseDown;
	->Resize = SystemEventHandler->LayoutControl_Resize;
	->MouseUp = SystemWindowsFormsMouseEventHandler->LayoutControl_MouseUp;
	this._hScrollBarPanel.ResumeLayout(false)this.ResumeLayout(false)
}

