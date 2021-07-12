using System;
using System.Collections;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Windows.Forms;
using SharpGL;
using System.Runtime.InteropServices;
using System.Reflection.Emit;


namespace MW5.ContourPlugin
{
    [DllImport("msvcrt.dll", EntryPoint = "memset", CallingConvention = CallingConvention.Cdecl, SetLastError = false)]
    [DllImport("msvcrt.dll", EntryPoint = "memcpy", CallingConvention = CallingConvention.Cdecl, SetLastError = false)]

    /// <summary>
    /// The main form class.
    /// </summary>
    public partial class SharpGLForm : Form
    {
        /// <summary>
        /// Initializes a new instance of the <see cref="SharpGLForm"/> class.
        /// </summary>
        public SharpGLForm()
        {
            InitializeComponent();
        }

        /// <summary>
        /// Handles the OpenGLDraw event of the openGLControl control.
        /// </summary>
        /// <param name="sender">The source of the event.</param>
        /// <param name="e">The <see cref="RenderEventArgs"/> instance containing the event data.</param>
        private void openGLControl_OpenGLDraw(object sender, RenderEventArgs e)
        {
            //  Get the OpenGL object.
            OpenGL gl = openGLControl.OpenGL;

            //  Clear the color and depth buffer.
            gl.Clear(OpenGL.GL_COLOR_BUFFER_BIT | OpenGL.GL_DEPTH_BUFFER_BIT);

            //  Load the identity matrix.
            gl.LoadIdentity();

            //  Rotate around the Y axis.
            gl.Rotate(rotation, 0.0f, 1.0f, 0.0f);

            //  Draw a coloured pyramid.
            gl.Begin(OpenGL.GL_TRIANGLES);
            gl.Color(1.0f, 0.0f, 0.0f);
            gl.Vertex(0.0f, 1.0f, 0.0f);
            gl.Color(0.0f, 1.0f, 0.0f);
            gl.Vertex(-1.0f, -1.0f, 1.0f);
            gl.Color(0.0f, 0.0f, 1.0f);
            gl.Vertex(1.0f, -1.0f, 1.0f);
            gl.Color(1.0f, 0.0f, 0.0f);
            gl.Vertex(0.0f, 1.0f, 0.0f);
            gl.Color(0.0f, 0.0f, 1.0f);
            gl.Vertex(1.0f, -1.0f, 1.0f);
            gl.Color(0.0f, 1.0f, 0.0f);
            gl.Vertex(1.0f, -1.0f, -1.0f);
            gl.Color(1.0f, 0.0f, 0.0f);
            gl.Vertex(0.0f, 1.0f, 0.0f);
            gl.Color(0.0f, 1.0f, 0.0f);
            gl.Vertex(1.0f, -1.0f, -1.0f);
            gl.Color(0.0f, 0.0f, 1.0f);
            gl.Vertex(-1.0f, -1.0f, -1.0f);
            gl.Color(1.0f, 0.0f, 0.0f);
            gl.Vertex(0.0f, 1.0f, 0.0f);
            gl.Color(0.0f, 0.0f, 1.0f);
            gl.Vertex(-1.0f, -1.0f, -1.0f);
            gl.Color(0.0f, 1.0f, 0.0f);
            gl.Vertex(-1.0f, -1.0f, 1.0f);
            gl.End();

            //  Nudge the rotation.
            rotation += 3.0f;
        }



        /// <summary>
        /// Handles the OpenGLInitialized event of the openGLControl control.
        /// </summary>
        /// <param name="sender">The source of the event.</param>
        /// <param name="e">The <see cref="System.EventArgs"/> instance containing the event data.</param>
        private void openGLControl_OpenGLInitialized(object sender, EventArgs e)
        {
            //  TODO: Initialise OpenGL here.

            //  Get the OpenGL object.
            OpenGL gl = openGLControl.OpenGL;

            //  Set the clear color.
            gl.ClearColor(0, 0, 0, 0);
        }

        /// <summary>
        /// Handles the Resized event of the openGLControl control.
        /// </summary>
        /// <param name="sender">The source of the event.</param>
        /// <param name="e">The <see cref="System.EventArgs"/> instance containing the event data.</param>
        private void openGLControl_Resized(object sender, EventArgs e)
        {
            //  TODO: Set the projection matrix here.

            //  Get the OpenGL object.
            OpenGL gl = openGLControl.OpenGL;

            //  Set the projection matrix.
            gl.MatrixMode(OpenGL.GL_PROJECTION);

            //  Load the identity.
            gl.LoadIdentity();

            //  Create a perspective transformation.
            gl.Perspective(60.0f, (double)Width / (double)Height, 0.01, 100.0);

            //  Use the 'look at' helper function to position and aim the camera.
            gl.LookAt(-5, 5, -5, 0, 0, 0, 0, 1, 0);

            //  Set the modelview matrix.
            gl.MatrixMode(OpenGL.GL_MODELVIEW);
        }

        /// <summary>
        /// The current rotation.
        /// </summary>
        private float rotation = 0.0f;
    }

    
    public class TPoint2D<T>
{
	T x;
	T y;
	TPoint2D(T xx, T yy) {x= xx; y= yy; }
};

    public class TPoint3D<T>
    {
	    public TPoint3D() {}
	    public TPoint3D(ref T xx, ref T yy, ref T zz) 
        {
            x=xx; 
            y=yy;
            z=zz;
        }
	    public T x;
	    public T y;
	    public T z;
        private bool Point3DCompare( ref TPoint3D<double> pt1,  ref TPoint3D<double> pt2)
        {
	        return pt1.z < pt2.z;
        }
    };

    public class TC3DData<T>
    {

        private	string	m_strLegend;
    public	TC3DData(string legend)
    {
        m_strLegend = legend;
    }
    public	TC3DData(ref TC3DData<T> rhs)
    {
    }
//    private	TC3DData<T>& operator=(const TC3DData<T>& rhs) {}

    public 	static TC3DData<T> GetInstance(string legend = "Untitled") 
    { 
        return new TC3DData<T>(legend); 
    }
    public 	void Clear() 
    { 
        m_strLegend = ""; 
        m_vecData.Clear(); 
    }
    public 	void AddData(double xdata, double ydata, double zdata) 
    { 

        TPoint3D<double> dd = new TPoint3D<double> (ref xdata, ref ydata, ref zdata);
        m_vecData.Add( dd ); 
    }
    public 	void SetAt(int index, double xdata, double ydata, double zdata) 
    {
		m_vecData[index].x = xdata; m_vecData[index].y = ydata; m_vecData[index].z = zdata; 
	}
    public	List<TPoint3D<double>> m_vecData;

//	void SetSize(int size) { m_vecData.Count = size; }
	int GetSize() { return m_vecData.Count(); }
	double GetXdata(int index) { return m_vecData[index].x; }
	double GetYdata(int index) { return m_vecData[index].y; }
	public double GetZdata(int index) { return m_vecData[index].z; }
}
    public class C3DGrapher
    {
    #region fields
  	int		m_nProjectionType;
    public double m_dXrange;
    public double m_dYrange;
    public double m_dZrange;
	bool	m_bDepthTest;
	bool	m_bCullFace;
	int		m_nShadeModel;
	int 	m_nPolygonMode;
	double m_dFOV;
	public double m_dXrot;
	public double m_dYrot;
	public double m_dZrot;
    public double m_dXtran;
    public double m_dYtran;
    public double m_dZtran;
    public string m_strTitle;
	public string m_strXtitle;
    public string m_strYtitle;
    public string m_strZtitle;
	int		m_nFontBase;
	Color	m_colBkGnd;

	int m_nSize; // size of m_listData
	public List< TC3DData<double> > m_listData;

	enum proj{ ORTHOGRAPHIC, PERSPECTIVE };
	enum fs{ FLAT, SMOOTH };
	enum off{ OUTLINE, FILL };
#endregion
        public Func<Color, float> GetRValue = (rgb) => ((float)rgb.R);
        public Func<Color, float> GetGValue = (rgb) => ((float)rgb.G);
        public Func<Color, float> GetBValue = (rgb) => ((float)rgb.B);

        public C3DGrapher()
    {
        m_nProjectionType = (int)proj.PERSPECTIVE;
	    m_dXrange = 100.0f;
	    m_dXrange = 100.0f;
	    m_dXrange = 100.0f;
	    m_bDepthTest = true;
	    m_bCullFace = true;
	    m_nShadeModel = (int)fs.SMOOTH;
	    m_nPolygonMode = (int)off.FILL;
	    m_dFOV = 45.0f;
	    m_dXrot = 20.0f;
	    m_dYrot = -20.0f;
	    m_dZrot = 0.0f;
	    m_dXtran = 0.0f;
	    m_dYtran = 0.0f;
	    m_dZtran = 0.0f;
	    m_strTitle = "Untitled";
	    m_strXtitle = "X";
	    m_strYtitle = "Y";
	    m_strZtitle = "Z";
	    m_nFontBase = 0;
	    m_colBkGnd = Color.FromArgb(127, 127, 0);
	    m_nSize = 0;
    }
        void Clear()
    {
	    m_listData.Clear();
        m_listData.RemoveAll(item=> item != null);
    }
        void Add3DData( ref TC3DData<double> pdata)
    {
	    m_listData.Add(pdata);
	    m_nSize++;
    }
	    void SetTitles(string title, string xTitle, string yTitle, string zTitle)
    {
	    m_strTitle = title;
	    m_strXtitle = xTitle;
	    m_strYtitle = yTitle;
	    m_strZtitle = zTitle;
    }
	// Getter & Setter
     void Resize(int cx, int cy)
    {
	            //  Get the OpenGL object.
        OpenGL gl = OpenGLControl.OpenGL;
	    if(cy==0)
		    cx = 1;

	    gl.Viewport(0, 0, cx, cy);
	    gl.MatrixMode(OpenGL.GL_PROJECTION);
	    gl.LoadIdentity();

	    if(m_nProjectionType == (int)proj.PERSPECTIVE) 
        {
		    double fAspect;
		    fAspect = (double)cx/(double)cy;
		    gl.Perspective(m_dFOV, fAspect, 1.0, m_dZrange*300);
	    }   
        else if(m_nProjectionType == (int)proj.ORTHOGRAPHIC) 
        {
		    if(cx <= cy)
			    gl.Ortho(-m_dXrange*1.2, m_dXrange*1.2, -m_dYrange*cy/cx*1.2, m_dYrange*cy/cx*1.2, m_dZrange*300.0, -300*m_dZrange);
		    else
			    gl.Ortho(-m_dXrange*cx/cy*1.2, m_dXrange*cx/cy*1.2, -m_dYrange*1.2, m_dYrange*1.2, 300.0*m_dZrange, -300*m_dZrange);
	    }   

	    gl.MatrixMode(OpenGL.GL_MODELVIEW);
//	END_GL
    }
    #region methods

        void SetAxisRange(double xRange, double yRange, double zRange)
        {
	        m_dXrange = xRange;
	        m_dYrange = yRange;
	        m_dZrange = zRange;
        }
        public void SetBkGndColor(Color col)
        {
            OpenGL gl = OpenGLControl.OpenGL;
	        m_colBkGnd = col;
	            //  Get the OpenGL object.
            gl.ClearColor(GetRValue(col) / (float)255.0, GetGValue(col) / (float)255.0, GetBValue(col) / (float)255.0, (float)1.0);
	//END_GL
        }
	    int GetProjectionType() { return m_nProjectionType; }
	    void SetXRotation(double rot) { m_dXrot = rot; }
	    double GetXRotation() { return m_dXrot; }
	    void SetYRotation(double rot) { m_dYrot = rot; }
	    double GetYRotation() { return m_dYrot; }
	    void SetZRotation(double rot) { m_dZrot = rot; }
	    double GetZRotation() { return m_dZrot; }
	    void SetXTranslation(double trans) { m_dXtran = trans; }
	    double GetXTranslation() { return m_dXtran; }
	    void SetYTranslation(double trans) { m_dYtran = trans; }
	    double GetYTranslation()  { return m_dYtran; }
	    void SetZTranslation(double trans) { m_dZtran = trans; }
	    double GetZTranslation() { return m_dZtran; }
	    void SetDepthTest(bool bTest) { m_bDepthTest = bTest; Initialize(); }
	    bool IsDepthTest() { return m_bDepthTest; }
	    void SetCullFace(bool bCull)  { m_bCullFace = bCull; Initialize(); }
	    bool IsCullFace() { return m_bCullFace; }
	    void SetShadeModel(int model)  { m_nShadeModel = model; Initialize(); }
	    int  GetShadeModel() { return m_nShadeModel; }
	    void SetPolygonMode(int mode) { m_nPolygonMode = mode; Initialize(); }
	    int  GetPolygonMode() { return m_nPolygonMode; }
	// Simple gl wrapper
//	GLenum GetError() { gl.GetError(); }
//	const GLubyte* ErrorString(GLenum errorCode) { return gl.uErrorString(errorCode); }
//	const GLubyte* glGetString(GLenum name)  { return gl.GetString(name); }
//	const GLubyte* gluGetString(GLenum name)  { return :: gluGetString(name); }
//protected:
    /*
    void SetWindowPixelFormat()
    {
	    PIXELFORMATDESCRIPTOR pfd = {
		sizeof(PIXELFORMATDESCRIPTOR),
			1,
			PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER, PFD_TYPE_RGBA,
			24, 
			0, 0, 0, 0, 0, 0,
			0, 0,
			0, 0, 0, 0, 0,
			32,
			0,
			0,
			PFD_MAIN_PLANE,
			0,
			0, 0, 0
	};

	int nPixelFormat = ChoosePixelFormat(m_hDC, &pfd);
	if(!SetPixelFormat(m_hDC, nPixelFormat, &pfd))
		throw CGrapherException(_T("Failed to set pixel format"));
}
    */
        public void PrintString(string str, double x, double y, double z)
        {
	            //  Get the OpenGL object.
            OpenGL gl = OpenGLControl.OpenGL;
	        gl.RasterPos(x, y, z);
	        gl.PushAttrib(OpenGL.GL_LIST_BIT);
	        gl.ListBase((uint)m_nFontBase-32);
            IntPtr sptr = Marshal.StringToHGlobalAnsi(str);
	        gl.CallLists(str.Length, OpenGL.GL_UNSIGNED_BYTE, sptr);
	        gl.PopAttrib();
//	END_GL
        }
        void Initialize()
        {
	            //  Get the OpenGL object.
            OpenGL gl = OpenGLControl.OpenGL;
	        gl.ClearDepth(1.0);
	        if(m_bDepthTest)
		        gl.Enable(OpenGL.GL_DEPTH_TEST);
	        else
		        gl.Disable(OpenGL.GL_DEPTH_TEST);
	        if(m_bCullFace)
		        gl.Enable(OpenGL.GL_CULL_FACE);
	        else
		        gl.Disable(OpenGL.GL_CULL_FACE);
	        if(m_nShadeModel == (int)fs.FLAT)
		        gl.ShadeModel(OpenGL.GL_FLAT);
	        else if(m_nShadeModel == (int)fs.SMOOTH)
		        gl.ShadeModel(OpenGL.GL_SMOOTH);

	        if(m_nPolygonMode == (int)off.FILL)
		        gl.PolygonMode(OpenGL.GL_FRONT_AND_BACK, OpenGL.GL_FILL);
	        else if(m_nPolygonMode == (int)off.OUTLINE)
		        gl.PolygonMode(OpenGL.GL_FRONT_AND_BACK, OpenGL.GL_LINE);
	        gl.ClearColor(GetRValue(m_colBkGnd)/255.0f, GetGValue(m_colBkGnd)/255.0f, GetBValue(m_colBkGnd)/255.0f, 1.0f);

	        gl.LineWidth(2.0f); // required
	        gl.PointSize(2.0f);
//	END_GL
    }
        void DeleteFont()
        {
	            //  Get the OpenGL object.
            OpenGL gl = OpenGLControl.OpenGL;
            if (m_nFontBase == 0)
		        return;
	        gl.DeleteLists((uint)m_nFontBase, 96);
//	END_GL
        }
#endregion
    }

    public class CSurfer : C3DGrapher  
    {
    
        static Func<int, int, int, Color> RGB = (r, g, b) => (Color.FromArgb(r, g, b));
        Color[] colors = new Color[11] { RGB(127, 127, 127), 
        RGB(0, 0, 127), 
        RGB(0, 0, 255), 
        RGB(0, 127, 127), 
        RGB(0, 255, 0), 
        RGB(127, 127, 0), 
        RGB(255, 255, 0), 
        RGB(0, 255, 255), 
        RGB(255, 0, 255), 
        RGB(255, 127, 0), 
        RGB(255, 0, 0) 
        };

        private const int BOUNDARY_LIST	= 1;
        private const int AXIS_LIST		= 2;
        private const int DATA_LIST		= 3;
        private const int WALL_LIST		= 4;
        private const int IMAGE_LIST	= 5;
  //  GLuint		g_nImageID;

	    Color	m_crBoundary;
	    bool		m_bBoundary;
	    bool		m_bWall;
	    double		m_dThicknessMin;
	    Image		m_pImage;
	    bool		m_bSupportImage;
	    bool		m_bShowImage;
	    bool		m_bShowLegend;

        public CSurfer()
        {
	        m_crBoundary = Color.FromArgb(255, 0, 255);
	        m_bBoundary = true;
	        m_bWall = true;
	        m_pImage = null;
	        m_bSupportImage = false;
	        m_bShowImage = false;
	        m_bShowLegend = true;
        }
	    void Init(object hWnd)
        {
	  //  C3DGrapher::Init(hWnd);

	        BuildBoundaryList();
	        BuildAxisList();
	        BuildDataList();
	           BuildWallList();

	    SetBkGndColor(Color.FromArgb(0, 0, 72));
        }
        void Destroy()
        {
                //  Get the OpenGL object.
            OpenGL gl = OpenGLControl.OpenGL;

                //  Clear the color and depth buffer.
            gl.Clear(OpenGL.GL_COLOR_BUFFER_BIT | OpenGL.GL_DEPTH_BUFFER_BIT);
	        gl.DeleteLists(BOUNDARY_LIST, WALL_LIST);
	        if(m_bSupportImage)
		        gl.DeleteLists(IMAGE_LIST, 1);
	        gl.End();

	        Destroy();
        }
	    void SetWall(bool wall){ m_bWall = wall; }
	    bool IsWall(){ return m_bWall; }
	    void SetLegend(bool legend){ m_bShowLegend = legend; }
	    bool IsLegend(){ return m_bShowLegend; }
	    void SetBoundary(bool bound){ m_bBoundary = bound; }
	    bool IsBoundary() { return m_bBoundary; }
	    void SetMinValue(double min) { m_dThicknessMin = min; }
        void Render()
        {
            OpenGL gl = OpenGLControl.OpenGL;
	    // Clear First
	        gl.Clear(OpenGL.GL_COLOR_BUFFER_BIT | OpenGL.GL_DEPTH_BUFFER_BIT);

	    // Start rendering
            gl.Begin(OpenGL.);
	        gl.PushMatrix();
	        gl.Translate(0, 0, -m_dZrange*2);
	        gl.Translate(0, 0, m_dZtran);
	        gl.Rotate(m_dXrot, 1.0, 0.0, 0.0);
	        gl.Rotate(m_dYrot, 0.0, 1.0, 0.0);
	        gl.Rotate(m_dZrot, 0.0, 0.0, 1.0);
	        if(m_bBoundary)
		        gl.CallList(BOUNDARY_LIST);
	        gl.CallList(AXIS_LIST);
	        gl.CallList(DATA_LIST);
	        if(m_bWall)
		        gl.CallList(WALL_LIST);
	        if(m_bSupportImage && m_bShowImage)
		        gl.CallList(IMAGE_LIST);
	        if(m_bShowLegend)
		        ShowLegend();
 	        gl.PopMatrix();
	    // Flush & Swap
	        gl.Flush();
	    //    SwapBuffers(m_hDC);
	        gl.End();
    }
        void ShowLegend()
        {
	        double x = m_dXrange/2;
	        double y = m_dYrange/2;
	        double z = m_dZrange/2;

	        rect rt;
        //	::GetClientRect(m_hWnd, &rt);
                OpenGL gl = OpenGLControl.OpenGL;
        //	BEGIN_GL
	        gl.PopMatrix();
	        gl.PushMatrix();
	        gl.Translate(0.0, 0.0, -4);

	        gl.Color(1.0, 1.0, 1.0);
	        gl.Ortho2D(0.0f, rt.right, 0, rt.bottom);
	        gl.Begin(OpenGL.GL_LINE_LOOP);
	        gl.Vertex(rt.right+rt.right/4.0f, y+rt.bottom+60);
	        gl.Vertex(rt.right+rt.right/4.0f, y+rt.bottom-300);
	        gl.Vertex(rt.right+rt.right/2.0f, y+rt.bottom-300);
	        gl.Vertex(rt.right+rt.right/2.0f, y+rt.bottom+60);
	        gl.End();

	        int size = 11;
	        int yoffset = 0;
	        string str;
	        for(int i=0; i<size; i++) {
		        gl.Color(GetRValue(colors[i]), GetGValue(colors[i]), GetBValue(colors[i]));
		        gl.Begin(OpenGL.GL_QUADS);
		        gl.Vertex(rt.right+20.0f+rt.right/4, y+rt.bottom-280+yoffset);
		        gl.Vertex(rt.right+20.0f+rt.right/3, y+rt.bottom-280+yoffset);
		        gl.Vertex(rt.right+20.0f+rt.right/3, y+rt.bottom-260+yoffset);
		        gl.Vertex(rt.right+20.0f+rt.right/4, y+rt.bottom-260+yoffset);
		        gl.End();
		        str = String.Format("{0}", i*10);
		        PrintString(str, rt.right+30.0f+rt.right/3, y+rt.bottom-280+yoffset, 0);
		        yoffset += 30;
	        }
             gl.End();
        //	END_GL
        }


        void BuildBoundaryList()
        {
	                //  Get the OpenGL object.
	        double x = m_dXrange/2;
	        double y = m_dYrange/2;
	        double z = m_dZrange/2;
            OpenGL gl = OpenGLControl.OpenGL;
	        gl.NewList(BOUNDARY_LIST, OpenGL.GL_COMPILE);
	        gl.Color(GetRValue(m_crBoundary), GetGValue(m_crBoundary), GetBValue(m_crBoundary));

	        gl.Begin(OpenGL.GL_LINE_LOOP);
	
	        gl.Vertex(-x,-y,-z);
	        gl.Vertex(x-1,-y,-z);
	        gl.Vertex(x-1,y-1,-z);
	        gl.Vertex(-x,y-1,-z);
	        gl.End();

	        gl.Begin(OpenGL.GL_LINE_LOOP);
	        gl.Vertex(-x,-y,z-1);
	        gl.Vertex(x-1,-y,z-1);
	        gl.Vertex(x-1,y-1,z-1);
	        gl.Vertex(-x,y-1,z-1);
	        gl.End();

	        gl.Begin(OpenGL.GL_LINES);
	        gl.Vertex(-x,-y,-z);
	        gl.Vertex(-x,-y,z-1);

	        gl.Vertex(x-1,-y,-z);
	        gl.Vertex(x-1,-y,z-1);

	        gl.Vertex(x-1,y-1,-z);
	        gl.Vertex(x-1,y-1,z-1);

	        gl.Vertex(-x,y-1,-z);
	        gl.Vertex(-x,y-1,z-1);

	        gl.End();
	        gl.EndList();
	    //END_GL
    }

        void BuildAxisList()
        {
	        double x = m_dXrange/2;
	        double y = m_dYrange/2;
	        double z = m_dZrange/2;

	                //  Get the OpenGL object.
            OpenGL gl = OpenGLControl.OpenGL;
	        gl.NewList(AXIS_LIST, OpenGL.GL_COMPILE);
	    // x axis(x-coord)
	        gl.Begin(OpenGL.GL_LINES);
	        gl.Color(255, 255, 255);
	        gl.Vertex(-x, -y, -z);
	        gl.Vertex(x, -y, -z);
	        gl.End();
	        PrintString(m_strXtitle, x+10, -y-10, -z);

	    // y axis(thickness)
	        gl.Begin(OpenGL.GL_LINES);
	        gl.Color(255, 255, 255);
	        gl.Vertex(-x, -y, -z);
	        gl.Vertex(-x, y, -z);
	        gl.End();
	        PrintString(m_strYtitle, -x, y+10, -z);

	    // z axis(y-coord)
	        gl.Begin(OpenGL.GL_LINES);
	        gl.Color(255, 255, 255);
	        gl.Vertex(-x, -y, -z);
	        gl.Vertex(-x, -y, z);
	        gl.End();
	        PrintString(m_strZtitle, -x-20, -y-10, z+10);

	        gl.EndList();
    //	END_GL
    }

        void BuildDataList()
        {
	                //  Get the OpenGL object.
	        TC3DData<double> pdata;

	        double xPos, yPos, thickness;
	        double x, y, z;
	        OpenGL gl = OpenGLControl.OpenGL;
	    // We'll have only one C3DData*
	        pdata = m_listData.First();

	        gl.NewList(DATA_LIST, OpenGL.GL_COMPILE);
	        double i;
	        for(double j=0; j<m_dZrange-1; j+=1) {
		        gl.Begin(OpenGL.GL_TRIANGLE_STRIP);
		        i = 0;
		        xPos = i;
		        yPos = j;
		        thickness = pdata.GetZdata((int)(i + m_dXrange*j));
		        x = -m_dXrange/2+xPos;
		        y = -m_dYrange/2+thickness;
		        z = -m_dZrange/2+yPos;
		        SetDataColor(thickness);
		        gl.Vertex(x, y, z);
		        for(i=0; i<m_dXrange; i+=1) 
                {
			        xPos = i;
			        yPos = j+1;
			        thickness = pdata.GetZdata((int)(i + m_dXrange*(j+1)));
			        x = -m_dXrange/2+xPos;
			        y = -m_dYrange/2+thickness;
			        z = -m_dZrange/2+yPos;
			        SetDataColor(thickness);
			        gl.Vertex(x, y, z);

			        xPos = i+1;
			        yPos = j;
			        thickness = pdata.GetZdata((int)(i + 1 + m_dXrange*j));
			        x = -m_dXrange/2+xPos;
			        y = -m_dYrange/2+thickness;
			        z = -m_dZrange/2+yPos;
			        SetDataColor(thickness);
			        gl.Vertex(x, y, z);
		    }
		    gl.End();
	    }
	    gl.EndList();
    //	END_GL
    }

        void BuildWallList()
        {
	                //  Get the OpenGL object.
            OpenGL gl = OpenGLControl.OpenGL;
            TC3DData<double> pdata;
	        double xPos, yPos, thickness;
	        double x, y, z;
	        pdata = m_listData.First();

	        gl.NewList(WALL_LIST, OpenGL.GL_COMPILE);
	    // x-t plane where y=0
	        gl.FrontFace(OpenGL.GL_CCW);
	        gl.Begin(OpenGL.GL_QUAD_STRIP);
	        xPos = 0;
	        yPos = 0;
	        thickness = 0;
	        x = -m_dXrange/2+xPos;
	        y = -m_dYrange/2+thickness;
	        z = -m_dZrange/2+yPos;
	        SetDataColor(thickness);
	        gl.Vertex(x, y, z);
	        SetDataColor(thickness);
	        thickness = pdata.GetZdata(0);
	        y = -m_dYrange/2+thickness;
	        gl.Vertex(x, y, z);
	        for(int i=1; i<m_dXrange; i++) 
            {
		        xPos = (double)i;
		        thickness = 0;
		        x = -m_dXrange/2+xPos;
		        y = -m_dYrange/2+thickness;
		        SetDataColor(thickness);
		        gl.Vertex(x, y, z);
		        thickness = pdata.GetZdata(i);
		        y = -m_dYrange/2+thickness;
		        SetDataColor(thickness);
		        gl.Vertex(x, y, z);
	        }
	        gl.End();
	    // x-t plane where y=height
	        gl.FrontFace(OpenGL.GL_CW);
	        gl.Begin(OpenGL.GL_QUAD_STRIP);
	        xPos = 0;
	        yPos = m_dZrange -1;
	        thickness = 0;
	        x = -m_dXrange/2+xPos;
	        y = -m_dYrange/2+thickness;
	        z = -m_dZrange/2+yPos;
	        SetDataColor(thickness);
	        gl.Vertex(x, y, z);
	        thickness = pdata.GetZdata((int)(m_dXrange*(m_dZrange-1)));
	        y = -m_dYrange/2+thickness;
	        SetDataColor(thickness);
	        gl.Vertex(x, y, z);
	        for(int i=1; i<m_dXrange; i++) 
            {
		        xPos = (double)i;
		        thickness = 0;
		        x = -m_dXrange/2+xPos;
		        y = -m_dYrange/2+thickness;
		        SetDataColor(thickness);
		        gl.Vertex(x, y, z);
		        thickness = pdata.GetZdata((int)(m_dXrange*(m_dZrange-1) + i));
		        y = -m_dYrange/2+thickness;
		        SetDataColor(thickness);
		        gl.Vertex(x, y, z);
	        }
	        gl.End();
	    // y-t plane where x=0
	        gl.FrontFace(OpenGL.GL_CW);
	        gl.Begin(OpenGL.GL_QUAD_STRIP);
	        xPos = 0;
	        yPos = 0;
	        thickness = 0;
	        x = -m_dXrange/2+xPos;
	        y = -m_dYrange/2+thickness;
	        z = -m_dZrange/2+yPos;
	        SetDataColor(thickness);
	        gl.Vertex(x, y, z);
	        thickness = pdata.GetZdata(0);
	        y = -m_dYrange/2+thickness;
	        SetDataColor(thickness);
	        gl.Vertex(x, y, z);
	        for(int i=1; i<m_dZrange; i++) 
            {
		        yPos = (double)i;
		        thickness = 0;
		        y = -m_dYrange/2+thickness;
		        z = -m_dZrange/2+yPos;
		        SetDataColor(thickness);
		        gl.Vertex(x, y, z);
		        thickness = pdata.GetZdata((int)(i*m_dXrange));
		        y = -m_dYrange/2+thickness;
		        SetDataColor(thickness);
		        gl.Vertex(x, y, z);
	        }
	        gl.End();
	    // y-t plane where x=width
	        gl.FrontFace(OpenGL.GL_CCW);
	        gl.Begin(OpenGL.GL_QUAD_STRIP);
	        xPos = m_dXrange-1;
	        yPos = 0;
	        thickness = 0;
	        x = -m_dXrange/2+xPos;
	        y = -m_dYrange/2+thickness;
	        z = -m_dZrange/2+yPos;
	        SetDataColor(thickness);
	        gl.Vertex(x, y, z);
	        thickness = pdata.GetZdata(0);
	        y = -m_dYrange/2+thickness;
	        SetDataColor(thickness);
	        gl.Vertex(x, y, z);
	        for(int i=1; i<m_dZrange; i++) 
            {
		        yPos = (double)i;
		        thickness = 0;
		        y = -m_dYrange/2+thickness;
		        z = -m_dZrange/2+yPos;
		        SetDataColor(thickness);
		        gl.Vertex(x, y, z);
		        thickness = pdata.GetZdata((int)(i*m_dXrange + m_dXrange - 1));
		        y = -m_dYrange/2+thickness;
		        SetDataColor(thickness);
		        gl.Vertex(x, y, z);
	        }
	        gl.End();
	        gl.EndList();
    //	END_GL
    }

        void CShowLegend() 
        {
	        double x = m_dXrange/2;
	        double y = m_dYrange/2;
	        double z = m_dZrange/2;

	        OpenGL gl = OpenGLControl.OpenGL;
	        CRect rt;
	    //    ::GetClientRect(m_hWnd, &rt);

	                //  Get the OpenGL object.

	        gl.PopMatrix();
	        gl.PushMatrix();
	        gl.Translate(0.0, 0.0, -4);

	        gl.Color(1.0, 1.0, 1.0);
	        gl.Ortho(0.0f, rt.right, 0, rt.bottom);
	        gl.Begin(OpenGL.GL_LINE_LOOP);
	        gl.Vertex(rt.right+rt.right/4.0f, y+rt.bottom+60);
	        gl.Vertex(rt.right+rt.right/4.0f, y+rt.bottom-300);
	        gl.Vertex(rt.right+rt.right/2.0f, y+rt.bottom-300);
	        gl.Vertex(rt.right+rt.right/2.0f, y+rt.bottom+60);
	        gl.End();

	        int size = 11;
	        int yoffset = 0;
	        string str;
	        for(int i=0; i<size; i++) 
            {
		        gl.Color(GetRValue(colors[i]), GetGValue(colors[i]), GetBValue(colors[i]));
		        gl.Begin(OpenGL.GL_QUADS);
		        gl.Vertex(rt.right+20.0f+rt.right/4, y+rt.bottom-280+yoffset);
		        gl.Vertex(rt.right+20.0f+rt.right/3, y+rt.bottom-280+yoffset);
		        gl.Vertex(rt.right+20.0f+rt.right/3, y+rt.bottom-260+yoffset);
		        gl.Vertex(rt.right+20.0f+rt.right/4, y+rt.bottom-260+yoffset);
		        gl.End();

		        str = String.Format("{0}", i*10);
		        PrintString(str, rt.right+30.0f+rt.right/3, y+rt.bottom-280+yoffset, 0);
		        yoffset += 30;
	    }

    //	END_GL
    }

        void SetDataColor(double thickness)
        {
            OpenGL gl = OpenGLControl.OpenGL;
            if (m_dYrange == m_dThicknessMin) 
            {
		                    //  Get the OpenGL object.
		        gl.Color(255, 0, 0);
		     //   END_GL
	        }
            int i = 0;
	        double ratio = (thickness-m_dThicknessMin) / (m_dYrange-m_dThicknessMin);
	        int size = 11;
	        int nRatio = Convert.ToInt32(ratio) * (size - 1);

	        Color col = colors[nRatio];
	                    //  Get the OpenGL object.
	        gl.Color(GetRValue(col), GetGValue(col), GetBValue(col));
    //	    END_GL
        }

}

    public unsafe class Program
    {
     public delegate void MemCpyFunction(void *des, void *src, uint bytes);

     private static readonly MemCpyFunction MemCpy;

     static Program()
     {
         var dynamicMethod = new DynamicMethod
         (
             "MemCpy",
             typeof(void),
             new [] { typeof(void *), typeof(void *), typeof(uint) },
             typeof(Program)
         );

         var ilGenerator = dynamicMethod.GetILGenerator();

         ilGenerator.Emit(OpCodes.Ldarg_0);
         ilGenerator.Emit(OpCodes.Ldarg_1);
         ilGenerator.Emit(OpCodes.Ldarg_2);

         ilGenerator.Emit(OpCodes.Cpblk);
         ilGenerator.Emit(OpCodes.Ret);

         MemCpy = (MemCpyFunction)dynamicMethod
                     .CreateDelegate(typeof(MemCpyFunction));
 }
    }
    // Matrix.h: interface for the Matrix class.
//
//////////////////////////////////////////////////////////////////////
class TMatrix <T> : ICollection<T>
{
    public static extern IntPtr MemSet(IntPtr dest, int c, int count);
    public static extern IntPtr memcpy(IntPtr dest, IntPtr src, UIntPtr count);
	// getter
     public T[] m_arByte;
     int m_nWidth;
     int m_nHeight;
    
    int GetWidth() 
    { 
        return m_nWidth; 
    }
	int GetHeight()
    {
        return m_nHeight;
    }

public TMatrix(int nWidth, int nHeight)
{
	m_nWidth = nWidth;
    m_nHeight = nHeight;
    int nTotalSize = nWidth * nHeight;
	m_arByte = new T[nTotalSize];
	MemSet(m_arByte, 0, Marshal.SizeOf(T) * nTotalSize);
}
    
public TMatrix()
{
    m_nWidth = 0; 
    m_nHeight = 0; 
    m_arByte = null;
}

public TMatrix(int nWidth, int nHeight, T[] pByte)
{
	m_nWidth = nWidth;
    m_nHeight = nHeight;
	int nTotalSize = nWidth * nHeight;
	m_arByte = new T[nTotalSize];
  //  Marshal.Copy(pByte, m_arByte,0, Marshal.SizeOf(T)*nTotalSize);
    memcpy(m_arByte, pByte, Marshal.SizeOf(T) * nTotalSize);
}

public TMatrix(ref TMatrix<T> rhs) 
{
	m_nWidth = rhs.m_nWidth;
	m_nHeight = rhs.m_nHeight;
	int nTotalSize = m_nWidth * m_nHeight;
	m_arByte = new T[nTotalSize];
    Marshal.Copy(rhs.m_arByte, m_arByte,0, Marshal.SizeOf(T)*nTotalSize);
}

public void SetDimension(int nWidth, int nHeight) 
{
	Clean();
	m_nWidth = nWidth;
	m_nHeight = nHeight;
	int nTotalSize = m_nWidth * m_nHeight;
	m_arByte = new T[nTotalSize];
	MemSet(m_arByte, 0, Marshal.SizeOf(T) * nTotalSize);
}

void ZeroAll() 
{
	memset(m_arByte, 0, Marshal.SizeOf(T) * m_nWidth * m_nHeight);
}

void Clean() 
{
	this.m_nWidth = 0;
	this.m_nHeight = 0;
	if(m_arByte.Length > 0) 
    {
		//m_arByte.;
		m_arByte = null;
	}
}
    // Declare an array to store the data elements. 
 //   private T[] arr;

    // Define the indexer, which will allow client code 
    // to use [] notation on the class instance itself. 
    public T this[int i]
    {
        get
        {
            // This indexer is very simple, and just returns or sets 
            // the corresponding element from the internal array. 
            return m_arByte[i];
        }
        set
        {
            m_arByte[i] = value;
        }
    }
/*
static TMatrix<T> operator=(TMatrix<T> rhs) 
{
	if(rhs == this)
		return this;

	if(!IsSameDimension(rhs)) {
		m_nWidth = rhs.m_nWidth;
		m_nHeight = rhs.m_nHeight;

		if(m_arByte)
			Clean();

		int nTotalSize = m_nWidth * m_nHeight;
		m_arByte = new T[nTotalSize];
	}

	memcpy(m_arByte, rhs.m_arByte, sizeof(T) * m_nWidth * m_nHeight);

	return *this;
}
*/
static void operator+(TMatrix<T> rhs)
{
//	if(m_nWidth != rhs.GetWidth() || m_nHeight != rhs.GetHeight())
//		throw MatrixException(_T("Different dimension in argument") + LOCATION);
    ZeroAll();
	int nTotalByte = m_nWidth * m_nHeight;
	for(int i=0; i<nTotalByte; i++) 
    {
		m_arByte[i] = m_arByte[i] + rhs[i];
		if(m_arByte[i] > 255)
			m_arByte[i] = 255;
	}
}

static void operator-(TMatrix<T> rhs)
{

    ZeroAll();
	int nTotalByte = m_nWidth * m_nHeight;
	for(int i=0; i<nTotalByte; i++) 
    {
		m_arByte[i] = abs( m_arByte[i] - rhs[i]);
		if(m_arByte[i] > 255)
			m_arByte[i] = 255;
	}
}
/*
void PriorityAdd(ref TMatrix<T> rhs)
{

	int nTotalByte = m_nWidth * m_nHeight;
	for(int i=0; i<nTotalByte; i++)
		m_arByte[i] = Max(m_arByte[i], rhs[i]);
}

T[] GetRow(int nIndex)
{

	T[] pByte = m_arByte;
	pByte += m_nWidth * nIndex * Marshal.SizeOf(T);
	return pByte;
}

T[] GetArray() 
{
	return m_arByte;
}
void MakeSameDimension(ref TMatrix<T> output)
{
	if(output.m_nHeight != m_nHeight || output.m_nWidth != m_nWidth) 
    {
		output.Clean();
		output.m_nHeight = m_nHeight;
		output.m_nWidth = m_nWidth;
		output.m_arByte = new T[m_nWidth * m_nHeight];
		memset(output.m_arByte, 0, Marshal.SizeOf(T) * m_nHeight * m_nWidth);
	}
}
*/

bool IsSameDimension(ref TMatrix<T> rhs) 
{
	if(m_nWidth == rhs.m_nWidth && m_nHeight == rhs.m_nHeight)
		return true;
	else
		return false;
}



    // The unsafe keyword allows pointers to be used in the following method. 
/*
    static unsafe void Copy(T[] source, int sourceOffset, T[] target, int targetOffset, int count)
    {
        // If either array is not instantiated, you cannot complete the copy. 
        if ((source == null) || (target == null))
        {
            throw new System.ArgumentException();
        }

        // If either offset, or the number of bytes to copy, is negative, you 
        // cannot complete the copy. 
        if ((sourceOffset < 0) || (targetOffset < 0) || (count < 0))
        {
            throw new System.ArgumentException();
        }

        // If the number of bytes from the offset to the end of the array is  
        // less than the number of bytes you want to copy, you cannot complete 
        // the copy.  
        if ((source.Length - sourceOffset < count) ||
            (target.Length - targetOffset < count))
        {
            throw new System.ArgumentException();
        }
        
        // The following fixed statement pins the location of the source and 
        // target objects in memory so that they will not be moved by garbage 
        // collection. 
        fixed (T* pSource = source, pTarget = target)
        {
            // Set the starting points in source and target for the copying. 
            T* ps = pSource + sourceOffset;
            T* pt = pTarget + targetOffset;

            // Copy the specified number of bytes from source to target. 
            for (int i = 0; i < count; i++)
            {
                *pt = *ps;
                pt++;
                ps++;
            }
        }
    }
*/

}

// Kriging.h: interface for the Kriging class.
//
//////////////////////////////////////////////////////////////////////

class TKriging< T, TPoint3D<T>>
{
    Func<TPoint3D<double>, double, double, double> GetDistance = (start, xpos, ypos) =>	 
        Math.Sqrt(Math.Pow((start.x - xpos), 2) + Math.Pow(( start.y - ypos), 2));
 
    Func<TPoint3D<double>, TPoint3D<double>,int, double> GetDistance = ( start, end, i) =>
         Math.Sqrt(Math.Pow( (end.x - start.x), 2) + Math.Pow((end.y -start.y), 2) );

	TMatrix<T> m_matA;

    public	TKriging(List<TPoint3D<T>> list, double dSemivariance) 
	{
        double m_dSemivariance= dSemivariance;
		int m_nSize = list.Count;

		m_matA.SetDimension(m_nSize, m_nSize);

		for(int j=0; j<m_nSize; j++) {
			for(int i=0; i<m_nSize; i++) {
				if(i == m_nSize-1 || j == m_nSize-1) {
					m_matA(i, j) = 1;
					if(i == m_nSize-1 && j == m_nSize-1)
						m_matA(i, j) = 0;
					continue;
				}
				m_matA(i, j) = ::GetDistance(first, i, j) * dSemivariance;
			}
		}
		int nD;
		LUDecompose(m_matA, m_Permutation, nD);
	}
	    double GetInterpolatedZ(double xpos, double ypos, ForwardIterator first, ForwardIterator last) throw(InterpolaterException)
	    {
		    std::vector<double> vecB(m_nSize);
		    for(int i=0; i<m_nSize; i++) {
			    double dist = ::GetDistance(xpos, ypos, first, i);
			    vecB[i] = dist * m_dSemivariance;
		    }
		    vecB[m_nSize-1] = 1;

		    LUBackSub(m_matA, m_Permutation, vecB);

		double z = 0;
		for(int i=0; i<m_nSize-1; i++) {
			double inputz = (*(first+i)).z;
			z += vecB[i] * inputz;
		}
		if(z < 0)
			z = 0;
		return z;
	}
private:
	TMatrix<T> m_matA;
	vector<int> m_Permutation;
	int m_nSize;
	double m_dSemivariance;
};

//typedef TKriging<double, Point3D*>> Kriging;
//typedef  Kriging;
Func<> Kriging = ()=>TKriging<double, vector<Point3D>::iterator>

#endif // !defined(AFX_KRIGING_H__2D4FB688_334E_464E_9E9F_55D489A8E5FC__INCLUDED_)
}
