using System;
using System.Diagnostics;
using System.Windows.Forms;
// using MW5.Api.Concrete;
using MW5.DI.Castle;
using MW5.Helpers;
using MW5.Plugins.Mvp;
using MW5.Plugins.Services;
using MW5.Services.Concrete;
using MW5.Shared;
using MW5.Views;

namespace MW5
{
    public partial class Program : UserControl
    {
       public static Stopwatch Timer = new Stopwatch();
   //    IApplicationContainer container;

       public Program()
        {
            InitializeComponent();
/*
            var logger = new LoggingService();
            logger.Info("APPLICATION STARTUP");

            ShowSplashScreen();

            Timer.Start();

            container = CreateContainer();
            CompositionRoot.Compose(container);

            SplashView.Instance.ShowStatus("Loading config");
            LoadConfig(container);

            SplashView.Instance.ShowStatus("Running application");
//            container.Run<MainPresenter>();
           */
        }
       [STAThread]
       private void MainThread()
       {
 //          Application.EnableVisualStyles();

//           Application.SetCompatibleTextRenderingDefault(false);

//           ExceptionHandler.Attach();

           //DumpFormats();

           var logger = new LoggingService();
           logger.Info("APPLICATION STARTUP");

           ShowSplashScreen();

           Timer.Start();

           var container = CreateContainer();
           CompositionRoot.Compose(container);

           SplashView.Instance.ShowStatus("Loading config");
           LoadConfig(container);

           this.toolStripMenuLoadMW5.Enabled = false;
           this.button1.Enabled = false;
           this.menuStrip1.Update();
           SplashView.Instance.ShowStatus("Running application");
           container.Run<MainPresenter>();
       }

        private static IApplicationContainer CreateContainer()
        {
            // Switch the class here and change the using directive above to use another one
            // Also switch references.

            // LightInjectContainer
            // NinjectContainer
            // UnityApplicationContainer
            // return  new NinjectContainer();
            return new WindsorCastleContainer();
        }

        private static void LoadConfig(IApplicationContainer container)
        {
            Logger.Current.Trace("Start LoadConfig");
            MapInitializer.InitMapConfig();

            Logger.Current.Trace("Before container.GetSingleton");
            var configService = container.GetSingleton<IConfigService>();
            Logger.Current.Trace("After container.GetSingleton");

            configService.LoadAll();
            Logger.Current.Trace("End LoadConfig");
        }

        private static void ShowSplashScreen()
        {
            var splashScreen = SplashView.Instance;
            splashScreen.ShowStatus("Composing DI container");
            splashScreen.Show();
            Application.DoEvents();
        }

        private void UserControl1_Validated(object sender, EventArgs e)
        {

        }

        private void button1_Click(object sender, EventArgs e)
        {
            button1.Visible = false;

            MainThread();

        }

        private void menuStrip1_ItemClicked(object sender, ToolStripItemClickedEventArgs e)
        {
            if (e.ClickedItem == this.toolStripMenuLoadMW5)
            {
                MainThread();

            }
            else if (e.ClickedItem == this.toolStripMenuHelp)
            {
                this.webBrowser1.Navigate("http://topo.isurvey.com.ng/topographicxGIS.html");
                this.webBrowser1.Update();
                button1.Visible = true;
            }
            else if (e.ClickedItem == this.toolStripMenuSPanel)
            {
                this.webBrowser1.Navigate("http://ogun.surveyorspanel.com/");
                this.webBrowser1.Update();
                button1.Visible = true;
            }

        }
    }
}
