using System;
using System.IO.Ports;
using System.Windows.Forms;

namespace seriport
{
    public partial class MainForm : Form
    {
        Timer saatTimer = new Timer();
        string gelenTampon = "";

        public MainForm()
        {
            InitializeComponent();
            textBoxSaat.ReadOnly = false;
            textBoxSaat.MaxLength = 8;
            textBoxPcSaat.ReadOnly = true;
            textBoxGidecekVeri.MaxLength = 16;
            textBoxGelenVeri.ReadOnly = true;
            textBoxPcSaat.Text = DateTime.Now.ToString("HH:mm:ss");
            saatTimer.Interval = 250;
            saatTimer.Tick += SaatTimerTick;
            saatTimer.Start();
            FormClosed += MainFormClosed;
            // Takili port varsa ilkini yaz. COM numarasi elle degistirilebilir.
            string[] portlar = SerialPort.GetPortNames();
            if (Array.IndexOf(portlar, textBoxComNo.Text) < 0 && portlar.Length > 0)
                textBoxComNo.Text = portlar[0];
        }

        void SaatTimerTick(object sender, EventArgs e)
        {
            textBoxPcSaat.Text = DateTime.Now.ToString("HH:mm:ss");
        }

        void ButtonPortAcClick(object sender, EventArgs e)
        {
            if (serialPort1.IsOpen) return;
            if (textBoxBaudrate.Text.Trim() != "9600") {
                MessageBox.Show("Tiva icin baudrate 9600 olmali.");
                return;
            }
            try {
                serialPort1.PortName = textBoxComNo.Text.Trim();
                serialPort1.BaudRate = 9600;
                serialPort1.DataBits = 8;
                serialPort1.Parity = Parity.None;
                serialPort1.StopBits = StopBits.One;
                serialPort1.Handshake = Handshake.None;
                serialPort1.WriteTimeout = 1000;
                gelenTampon = "";
                serialPort1.Open();
                Text = "seriport - Port acik";
            }
            catch (Exception hata) { MessageBox.Show(hata.Message); }
        }

        void ButtonPortCloseClick(object sender, EventArgs e)
        {
            try {
                if (serialPort1.IsOpen) serialPort1.Close();
                Text = "seriport - Port kapali";
            }
            catch (Exception hata) { MessageBox.Show(hata.Message); }
        }

        void Gonder(string veri)
        {
            if (!serialPort1.IsOpen) {
                MessageBox.Show("Once portu aciniz.");
                return;
            }
            try { serialPort1.Write(veri); }
            catch (Exception hata) { MessageBox.Show(hata.Message); }
        }

        bool YaziUygunMu(string yazi)
        {
            if (yazi.Length > 16) {
                MessageBox.Show("En fazla 16 karakter kullaniniz.");
                return false;
            }
            foreach (char c in yazi) {
                if (c < 32 || c > 126 || c == '#' || c == '*') {
                    MessageBox.Show("Turkce harf, # ve * kullanmayiniz.");
                    return false;
                }
            }
            return true;
        }

        void ButtonSeridenGonderClick(object sender, EventArgs e)
        {
            string yazi = textBoxGidecekVeri.Text;
            if (!YaziUygunMu(yazi)) return;
            Gonder("*" + yazi + "\n");
        }

        void ButtonIkisiniGonderClick(object sender, EventArgs e)
        {
            string yazi = textBoxGidecekVeri.Text;
            if (!YaziUygunMu(yazi)) return;
            if (!SaatUygunMu()) return;
            // Tek tik ve tek Write: once saat, hemen arkasindan yazi.
            Gonder("#" + textBoxSaat.Text + "*" + yazi + "\n");
        }

        bool SaatUygunMu()
        {
            DateTime saatDegeri;
            if (!DateTime.TryParseExact(textBoxSaat.Text, "HH:mm:ss",
                System.Globalization.CultureInfo.InvariantCulture,
                System.Globalization.DateTimeStyles.None, out saatDegeri)) {
                MessageBox.Show("Saati HH:mm:ss biciminde yaziniz. Ornek: 14:30:00");
                return false;
            }
            return true;
        }

        void ButtonSaatgonderClick(object sender, EventArgs e)
        {
            if (!SaatUygunMu()) return;
            Gonder("#" + textBoxSaat.Text);
        }

        void ButtonPcSaatGonderClick(object sender, EventArgs e)
        {
            // Elle yazilan kutuyu degistirmeden o anki PC saatini gonder.
            textBoxPcSaat.Text = DateTime.Now.ToString("HH:mm:ss");
            Gonder("#" + textBoxPcSaat.Text);
        }

        void SerialPort1DataReceived(object sender, SerialDataReceivedEventArgs e)
        {
            try {
                string veri = serialPort1.ReadExisting();
                BeginInvoke(new Action(delegate {
                    // Seri port bir saati parca parca getirebilir.
                    gelenTampon += veri;
                    int son;
                    while ((son = gelenTampon.IndexOf('\n')) >= 0) {
                        string satir = gelenTampon.Substring(0, son).TrimEnd('\r');
                        gelenTampon = gelenTampon.Substring(son + 1);
                        textBoxGelenVeri.Text = satir;
                    }
                    if (gelenTampon.Length > 256) gelenTampon = "";
                }));
            }
            catch (InvalidOperationException) { }
            catch (System.IO.IOException) { }
        }

        void MainFormClosed(object sender, FormClosedEventArgs e)
        {
            saatTimer.Stop();
            saatTimer.Dispose();
            if (serialPort1.IsOpen) serialPort1.Close();
        }
    }
}
