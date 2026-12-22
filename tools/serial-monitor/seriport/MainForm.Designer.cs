/*
 * Created by SharpDevelop.
 * User: Yusuf Ertuğrul
 * Date: 26.11.2026
 * Time: 10:24
 *
 * To change this template use Tools | Options | Coding | Edit Standard Headers.
 */
namespace seriport
{
	partial class MainForm
	{
		/// <summary>
		/// Designer variable used to keep track of non-visual components.
		/// </summary>
		private System.ComponentModel.IContainer components = null;

		/// <summary>
		/// Disposes resources used by the form.
		/// </summary>
		/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		protected override void Dispose(bool disposing)
		{
			if (disposing) {
				if (components != null) {
					components.Dispose();
				}
			}
			base.Dispose(disposing);
		}

		/// <summary>
		/// This method is required for Windows Forms designer support.
		/// Do not change the method contents inside the source code editor. The Forms designer might
		/// not be able to load this method if it was changed manually.
		/// </summary>
		private void InitializeComponent()
		{
			this.components = new System.ComponentModel.Container();
			this.textBoxComNo = new System.Windows.Forms.TextBox();
			this.label1 = new System.Windows.Forms.Label();
			this.buttonPortAc = new System.Windows.Forms.Button();
			this.label2 = new System.Windows.Forms.Label();
			this.textBoxBaudrate = new System.Windows.Forms.TextBox();
			this.serialPort1 = new System.IO.Ports.SerialPort(this.components);
			this.buttonPortClose = new System.Windows.Forms.Button();
			this.label3 = new System.Windows.Forms.Label();
			this.textBoxGidecekVeri = new System.Windows.Forms.TextBox();
			this.buttonSeridenGonder = new System.Windows.Forms.Button();
			this.label4 = new System.Windows.Forms.Label();
			this.textBoxGelenVeri = new System.Windows.Forms.TextBox();
			this.textBoxSaat = new System.Windows.Forms.TextBox();
			this.buttonSaatgonder = new System.Windows.Forms.Button();
			this.buttonIkisiniGonder = new System.Windows.Forms.Button();
			this.textBoxPcSaat = new System.Windows.Forms.TextBox();
            this.buttonPcSaatGonder = new System.Windows.Forms.Button();
            this.labelElleSaat = new System.Windows.Forms.Label();
            this.labelPcSaat = new System.Windows.Forms.Label();
            this.SuspendLayout();
			//
			// textBoxComNo
			//
			this.textBoxComNo.Location = new System.Drawing.Point(186, 53);
			this.textBoxComNo.Margin = new System.Windows.Forms.Padding(6);
			this.textBoxComNo.Name = "textBoxComNo";
			this.textBoxComNo.Size = new System.Drawing.Size(196, 38);
			this.textBoxComNo.TabIndex = 0;
			this.textBoxComNo.Text = "COM5";
			//
			// label1
			//
			this.label1.Location = new System.Drawing.Point(48, 46);
			this.label1.Margin = new System.Windows.Forms.Padding(6, 0, 6, 0);
			this.label1.Name = "label1";
			this.label1.Size = new System.Drawing.Size(103, 45);
			this.label1.TabIndex = 1;
			this.label1.Text = "comno";
			//
			// buttonPortAc
			//
			this.buttonPortAc.Location = new System.Drawing.Point(422, 40);
			this.buttonPortAc.Name = "buttonPortAc";
			this.buttonPortAc.Size = new System.Drawing.Size(157, 80);
			this.buttonPortAc.TabIndex = 2;
			this.buttonPortAc.Text = "PORTU AC";
			this.buttonPortAc.UseVisualStyleBackColor = true;
			this.buttonPortAc.Click += new System.EventHandler(this.ButtonPortAcClick);
			//
			// label2
			//
			this.label2.Location = new System.Drawing.Point(48, 126);
			this.label2.Name = "label2";
			this.label2.Size = new System.Drawing.Size(135, 47);
			this.label2.TabIndex = 3;
			this.label2.Text = "Baudrate";
			//
			// textBoxBaudrate
			//
			this.textBoxBaudrate.Location = new System.Drawing.Point(189, 126);
			this.textBoxBaudrate.Name = "textBoxBaudrate";
			this.textBoxBaudrate.Size = new System.Drawing.Size(193, 38);
			this.textBoxBaudrate.TabIndex = 4;
			this.textBoxBaudrate.Text = "9600";
			//
			// serialPort1
			//
			this.serialPort1.DataReceived += new System.IO.Ports.SerialDataReceivedEventHandler(this.SerialPort1DataReceived);
			//
			// buttonPortClose
			//
			this.buttonPortClose.Location = new System.Drawing.Point(422, 126);
			this.buttonPortClose.Name = "buttonPortClose";
			this.buttonPortClose.Size = new System.Drawing.Size(157, 85);
			this.buttonPortClose.TabIndex = 5;
			this.buttonPortClose.Text = "PORTU KAPAT";
			this.buttonPortClose.UseVisualStyleBackColor = true;
			this.buttonPortClose.Click += new System.EventHandler(this.ButtonPortCloseClick);
			//
			// label3
			//
			this.label3.Location = new System.Drawing.Point(57, 249);
			this.label3.Name = "label3";
			this.label3.Size = new System.Drawing.Size(152, 38);
			this.label3.TabIndex = 6;
			this.label3.Text = "gidenveri";
			//
			// textBoxGidecekVeri
			//
			this.textBoxGidecekVeri.Location = new System.Drawing.Point(215, 249);
			this.textBoxGidecekVeri.Name = "textBoxGidecekVeri";
			this.textBoxGidecekVeri.Size = new System.Drawing.Size(196, 38);
			this.textBoxGidecekVeri.TabIndex = 7;
			//
			// buttonSeridenGonder
			//
			this.buttonSeridenGonder.Location = new System.Drawing.Point(422, 242);
			this.buttonSeridenGonder.Name = "buttonSeridenGonder";
			this.buttonSeridenGonder.Size = new System.Drawing.Size(166, 50);
			this.buttonSeridenGonder.TabIndex = 8;
			this.buttonSeridenGonder.Text = "Gönder";
			this.buttonSeridenGonder.UseVisualStyleBackColor = true;
			this.buttonSeridenGonder.Click += new System.EventHandler(this.ButtonSeridenGonderClick);
			//
			// label4
			//
			this.label4.Location = new System.Drawing.Point(12, 326);
			this.label4.Name = "label4";
			this.label4.Size = new System.Drawing.Size(223, 74);
			this.label4.TabIndex = 9;
			this.label4.Text = "GELENVERİ";
			//
			// textBoxGelenVeri
			//
			this.textBoxGelenVeri.Location = new System.Drawing.Point(215, 326);
			this.textBoxGelenVeri.Name = "textBoxGelenVeri";
			this.textBoxGelenVeri.Size = new System.Drawing.Size(196, 38);
			this.textBoxGelenVeri.TabIndex = 10;
			//
			// textBoxSaat
			//
			this.textBoxSaat.Location = new System.Drawing.Point(215, 403);
			this.textBoxSaat.Name = "textBoxSaat";
			this.textBoxSaat.Size = new System.Drawing.Size(196, 38);
			this.textBoxSaat.TabIndex = 11;
			this.textBoxSaat.Text = "00:00:00";
			//
			// buttonSaatgonder
			//
			this.buttonSaatgonder.Location = new System.Drawing.Point(441, 395);
			this.buttonSaatgonder.Name = "buttonSaatgonder";
			this.buttonSaatgonder.Size = new System.Drawing.Size(370, 53);
			this.buttonSaatgonder.TabIndex = 12;
			this.buttonSaatgonder.Text = "Yazdığım Saati Gönder";
			this.buttonSaatgonder.UseVisualStyleBackColor = true;
			this.buttonSaatgonder.Click += new System.EventHandler(this.ButtonSaatgonderClick);
			//
			// MainForm
			//
			            // buttonIkisiniGonder
            this.buttonIkisiniGonder.Location = new System.Drawing.Point(610, 242);
            this.buttonIkisiniGonder.Name = "buttonIkisiniGonder";
            this.buttonIkisiniGonder.Size = new System.Drawing.Size(210, 70);
            this.buttonIkisiniGonder.TabIndex = 13;
            this.buttonIkisiniGonder.Text = "İkisini Gönder";
            this.buttonIkisiniGonder.UseVisualStyleBackColor = true;
            this.buttonIkisiniGonder.Click += new System.EventHandler(this.ButtonIkisiniGonderClick);
            this.Controls.Add(this.buttonIkisiniGonder);
			            // Elle yazilan saat ile PC saati ayri alanlarda gosterilir.
            this.labelElleSaat.Location = new System.Drawing.Point(25, 403);
            this.labelElleSaat.Size = new System.Drawing.Size(185, 38);
            this.labelElleSaat.Text = "Yazdığım saat";
            this.labelPcSaat.Location = new System.Drawing.Point(25, 480);
            this.labelPcSaat.Size = new System.Drawing.Size(185, 38);
            this.labelPcSaat.Text = "PC saati";
            this.textBoxPcSaat.Location = new System.Drawing.Point(215, 480);
            this.textBoxPcSaat.Name = "textBoxPcSaat";
            this.textBoxPcSaat.Size = new System.Drawing.Size(196, 38);
            this.textBoxPcSaat.TabIndex = 14;
            this.buttonPcSaatGonder.Location = new System.Drawing.Point(441, 472);
            this.buttonPcSaatGonder.Name = "buttonPcSaatGonder";
            this.buttonPcSaatGonder.Size = new System.Drawing.Size(370, 53);
            this.buttonPcSaatGonder.TabIndex = 15;
            this.buttonPcSaatGonder.Text = "PC Saatini Gönder";
            this.buttonPcSaatGonder.UseVisualStyleBackColor = true;
            this.buttonPcSaatGonder.Click += new System.EventHandler(this.ButtonPcSaatGonderClick);
            this.Controls.Add(this.labelElleSaat);
            this.Controls.Add(this.labelPcSaat);
            this.Controls.Add(this.textBoxPcSaat);
            this.Controls.Add(this.buttonPcSaatGonder);
            this.AutoScaleDimensions = new System.Drawing.SizeF(16F, 31F);
			this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
			this.ClientSize = new System.Drawing.Size(831, 560);
			this.Controls.Add(this.buttonSaatgonder);
			this.Controls.Add(this.textBoxSaat);
			this.Controls.Add(this.textBoxGelenVeri);
			this.Controls.Add(this.label4);
			this.Controls.Add(this.buttonSeridenGonder);
			this.Controls.Add(this.textBoxGidecekVeri);
			this.Controls.Add(this.label3);
			this.Controls.Add(this.buttonPortClose);
			this.Controls.Add(this.textBoxBaudrate);
			this.Controls.Add(this.label2);
			this.Controls.Add(this.buttonPortAc);
			this.Controls.Add(this.label1);
			this.Controls.Add(this.textBoxComNo);
			this.Font = new System.Drawing.Font("Microsoft Sans Serif", 16F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(162)));
			this.Margin = new System.Windows.Forms.Padding(6);
			this.Name = "MainForm";
			this.Text = "seriport";
			this.ResumeLayout(false);
			this.PerformLayout();
		}
		private System.Windows.Forms.Label labelElleSaat;
        private System.Windows.Forms.Label labelPcSaat;
        private System.Windows.Forms.TextBox textBoxPcSaat;
        private System.Windows.Forms.Button buttonPcSaatGonder;
        private System.Windows.Forms.Button buttonIkisiniGonder;
		private System.Windows.Forms.Button buttonSaatgonder;
		private System.Windows.Forms.TextBox textBoxSaat;
		private System.Windows.Forms.TextBox textBoxGelenVeri;
		private System.Windows.Forms.Label label4;
		private System.Windows.Forms.Button buttonSeridenGonder;
		private System.Windows.Forms.TextBox textBoxGidecekVeri;
		private System.Windows.Forms.Label label3;
		private System.Windows.Forms.Button buttonPortClose;
		private System.IO.Ports.SerialPort serialPort1;
		private System.Windows.Forms.TextBox textBoxBaudrate;
		private System.Windows.Forms.Label label2;
		private System.Windows.Forms.Button buttonPortAc;
		private System.Windows.Forms.Label label1;
		private System.Windows.Forms.TextBox textBoxComNo;
	}
}
