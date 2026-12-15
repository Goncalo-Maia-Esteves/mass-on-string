#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <gtk/gtk.h>
#include <cairo.h>
#include <math.h>

void get_screen_size ();
GtkWidget* create_scale_with_range(gdouble min, gdouble max, gint digits, gdouble value);
GtkWidget* create_spin_button (gdouble min, gdouble max, gint digits, gdouble value);
void spin_to_scale_value (GtkWidget *spin, gpointer *scale);
void scale_to_spin_value (GtkWidget *scale, gpointer *spin);
gboolean time_handler (GtkWidget *widget);
GtkWidget* create_toggle_button ();
void tb_click (GtkWidget *toggle_button, gpointer *darea);
void add_to_frames (gchar *str, GtkWidget *vbox, GtkWidget *scale, GtkWidget *spin, GtkWidget *label, GtkWidget *hbox, gfloat xalign, gfloat yalign);
gboolean simulation_drawing (GtkWidget  *darea, cairo_t *cr, gpointer data);
void ler_valor (GtkWidget *spin, gdouble *data);
void b_restart (GtkWidget *button, gpointer *data);
gboolean graf1_drawing (GtkWidget  *darea, cairo_t *cr, gpointer data);
gboolean graf2_drawing (GtkWidget  *darea, cairo_t *cr, gpointer data);
gboolean graf3_drawing (GtkWidget  *darea, cairo_t *cr, gpointer data);
  
GdkRectangle  geom;

//uso genérico
gchar str[70], *v, string[50];
GtkWidget *frame, *vbox0, *hbox0, *separator, *label;

//Box e window, principais
GtkWidget *mainwindow, *hbox1;
  
//Widgets lado esquerdo
GtkWidget *vbox_esq, *hbox_controlos, *vbox_m1, *vbox_m2, *vbox_m3, *frame_desenho, *darea_sim;
  
//Buttons
GtkWidget *TB_start, *hbox_TBs, *B_restart, *show_vect, *botao_help;

//Scales, spinbuttons, boxs e suas labels:(s_ - scale ; l_ - label)
GtkWidget *s_m1, *s_x01, *s_v01, *s_m2, *s_x02, *s_v02, *s_mr, *s_molak1, *s_molak2;
GtkWidget *l_m1, *l_x01, *l_v01, *l_m2, *l_x02, *l_v02, *l_mr, *l_molak1, *l_molak2;
GtkWidget *hbox_m1, *hbox_x01, *hbox_v01, *hbox_m2, *hbox_x02, *hbox_v02, *hbox_mr, *hbox_k1, *hbox_k2;
GtkWidget *spin_m1, *spin_x01, *spin_v01, *spin_m2, *spin_x02, *spin_v02, *spin_mr, *spin_k1, *spin_k2;

//pixpuf
GtkWidget *image1;
GdkPixbuf *pixbuf;

//Widgets lado direito
GtkWidget *vbox_drt1, *vbox_drt2, *frame_drt, *frame_graf1, *frame_graf2, *frame_graf3, *darea_graf1, *darea_graf2, *darea_graf3, *vbox_graf1, *vbox_graf2, *vbox_graf3, *scale_1escalay, *scale_1escalax, *scale_2escalay, *scale_2escalax, *scale_3escalay, *scale_3escalax, *combobox;
   
gchar *massa1 = {"Massa (m1):  "}, *x01 = {"Posição inicial (x01):  "}, *v01 = {"Velocidade inicial (v01):  "};
gchar *massa2 = {"Massa (m2):  "}, *x02 = {"Posição inicial (x02):  "}, *v02 = {"Velocidade inicial (v02):  "};
gchar *massar = {"Massa roldana (mr):  "}, *k1 = {"Coeficiente da mola (k1):  "}, *k2 = {"Coeficiente da mola (k2):  "};

gfloat width, height;
gdouble  nx1=0.250, nv1=-0.6, nx2=0.2, nv2=0.7, nk1=120., nk2=120., nm1=3., nm2=4., nmr=2., teta=0., v_ang=0.;
gdouble dt = 1.e-5;
gdouble r1 = 0.662, g1 = 0., b1 = 0.;
gdouble r2 = 0., g2 = 0.03, b2 = 0.392;
gdouble r3 = 0.7137, g3 = 0.357, b3 = 0.;
gdouble r4 = 0., g4 = 0.71, b4 = 0.071;
gdouble unidade_metr = 50, unidade_veloc = 18, unidade_ang = 26, unidade_v_ang = 10;

//Guardar valores
gint ponto = 0;
gdouble posicoes_m1[600], posicoes_m2[600], velocidades_m1[600], velocidades_m2[600], angulo_r [600], velocidade_angular_r [600];


int AndaPara = 0;
int h = 0;

int main(int argc, char *argv[])
{
  // Com escala fracionária, o GTK3 em Wayland falha os cliques, em X11 não
  // setenv porque um GDK_BACKEND exportado anula gdk_set_allowed_backends
  setenv ("GDK_BACKEND", "x11,*", 1);
  gtk_init(&argc, &argv);
  //Informações do ecrã

  get_screen_size ();
  width = geom.width;
  height = geom.height;

  //Criação da window principal
  
  mainwindow = gtk_window_new (GTK_WINDOW_TOPLEVEL);
  gtk_window_set_title (GTK_WINDOW(mainwindow),"Simulação: Massas, Molas e Roldana" );
  gtk_widget_set_size_request (GTK_WIDGET(mainwindow), width, height);
  gtk_window_set_position (GTK_WINDOW(mainwindow), GTK_WIN_POS_CENTER);
  gtk_window_fullscreen (GTK_WINDOW(mainwindow));
  
  g_signal_connect (G_OBJECT(mainwindow), "destroy", G_CALLBACK(gtk_main_quit), NULL);

  //Criação das boxes

  //Primeira box horizontal
  
  hbox1 = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 5);
  gtk_box_set_homogeneous (GTK_BOX(hbox1), FALSE);
  gtk_container_add (GTK_CONTAINER(mainwindow), hbox1);

  
  
  //Box vertical à esquerda e conteúdo
  
  vbox_esq = gtk_box_new (GTK_ORIENTATION_VERTICAL, 0);
  gtk_box_pack_start (GTK_BOX(hbox1), vbox_esq, TRUE, TRUE, 0);

  //Frame do desenho e sua drawing area
  frame_desenho = gtk_frame_new ("Desenho");
  gtk_box_pack_start (GTK_BOX(vbox_esq), frame_desenho, FALSE, TRUE, 0);
  gtk_widget_set_size_request (GTK_WIDGET(frame_desenho), 1225, 582) ;
  gtk_frame_set_label_align (GTK_FRAME(frame_desenho), 0.01, 0.5);

  darea_sim = gtk_drawing_area_new();
  gtk_container_add (GTK_CONTAINER(frame_desenho), darea_sim);
  g_signal_connect (G_OBJECT(darea_sim), "draw", G_CALLBACK(simulation_drawing), NULL);

  g_timeout_add (1, (GSourceFunc) time_handler, darea_sim);
  
  //Toggle button start stop, com imagem
  pixbuf = gdk_pixbuf_new_from_file ("Imagens/play_icon.png", NULL);
  image1 = gtk_image_new_from_pixbuf (pixbuf);
  g_object_unref (GDK_PIXBUF(pixbuf));
  
  TB_start = create_toggle_button ();
  gtk_button_set_image (GTK_BUTTON(TB_start), image1);
  hbox_TBs = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 3);
  gtk_box_pack_start (GTK_BOX(vbox_esq), hbox_TBs, FALSE, TRUE, 0);
  gtk_box_pack_start (GTK_BOX(hbox_TBs), TB_start, FALSE, FALSE, 0);

  g_signal_connect (G_OBJECT(TB_start), "clicked", G_CALLBACK (tb_click), NULL);

  //Button reiniciar
  pixbuf = gdk_pixbuf_new_from_file ("Imagens/restart_icon.png", NULL);
  image1 = gtk_image_new_from_pixbuf (pixbuf);
  g_object_unref (GDK_PIXBUF(pixbuf));
  
  B_restart = gtk_button_new ();
  gtk_button_set_image (GTK_BUTTON(B_restart), image1);
  gtk_box_pack_start (GTK_BOX(hbox_TBs), B_restart, FALSE, FALSE, 0);
  g_signal_connect (G_OBJECT(B_restart), "clicked", G_CALLBACK (b_restart), darea_sim);

  //Botão show vectors
  show_vect = gtk_toggle_button_new_with_label ("Show Vectors");
  gtk_box_pack_start (GTK_BOX(hbox_TBs), show_vect, FALSE, FALSE, 0);

  //Botão (Apenas para efeitos de estética)
  botao_help = gtk_button_new_with_label ("");
  gtk_box_pack_start (GTK_BOX(hbox_TBs), botao_help, TRUE, TRUE, 0);

  
  //Box dos controlos e suas scales
  hbox_controlos = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 0);
  gtk_box_pack_end (GTK_BOX(vbox_esq), hbox_controlos, FALSE, FALSE, 4);
  gtk_box_set_homogeneous (GTK_BOX(hbox_controlos), TRUE);

  frame = gtk_frame_new ("Corpo 1");
  gtk_box_pack_start (GTK_BOX(hbox_controlos), frame, TRUE, TRUE, 4);
  gtk_frame_set_label_align (GTK_FRAME(frame), 0.5, 0.5);

  //para ser ajustável em x
  hbox0 = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 0);
  gtk_container_add (GTK_CONTAINER(frame), hbox0);

  vbox_m1 = gtk_box_new (GTK_ORIENTATION_VERTICAL, 0);
  gtk_box_pack_end (GTK_BOX(hbox0), vbox_m1, TRUE, TRUE, 5);
  gtk_box_set_homogeneous (GTK_BOX(vbox_m1), TRUE);
  
  frame = gtk_frame_new ("Corpo 2");
  gtk_box_pack_start (GTK_BOX(hbox_controlos), frame, TRUE, TRUE, 4);
  gtk_frame_set_label_align (GTK_FRAME(frame), 0.5, 0.5);
			     
  //para ser ajustável em x
  hbox0 = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 0);
  gtk_container_add (GTK_CONTAINER(frame), hbox0);

  vbox_m2 = gtk_box_new (GTK_ORIENTATION_VERTICAL, 0);
  gtk_box_pack_end (GTK_BOX(hbox0), vbox_m2, TRUE, TRUE, 5);
  gtk_box_set_homogeneous (GTK_BOX(vbox_m2), TRUE);

  vbox_m3 = gtk_box_new (GTK_ORIENTATION_VERTICAL, 0);
  gtk_box_pack_start (GTK_BOX(hbox_controlos), vbox_m3, TRUE, TRUE, 4);
  gtk_box_set_homogeneous (GTK_BOX(vbox_m3), TRUE);



  
  //Scales com label e spinbutton
  
  //Scales, labels e spibutton corpo1
  //Massa corpo1
  hbox_m1 = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 0);            //Box com a label e spinbutton
  l_m1 = gtk_label_new(massa1);                                     //Label        
  spin_m1 = create_spin_button (1., 5., 2, 3.);                     //Spinbutton
  s_m1 = create_scale_with_range (1., 5., 2, 3.);                   //Scale
  v = NULL;
  add_to_frames (v, vbox_m1, s_m1, spin_m1, l_m1, hbox_m1, 0., 0.); //Posicionamento
  g_signal_connect (G_OBJECT(spin_m1), "changed", G_CALLBACK (spin_to_scale_value), s_m1);
  g_signal_connect (G_OBJECT(s_m1), "value-changed", G_CALLBACK (scale_to_spin_value), spin_m1);
  g_signal_connect (G_OBJECT(spin_m1), "changed", G_CALLBACK (ler_valor), &nm1);
  
  //Posição corpo1
  hbox_x01 = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 0);
  l_x01 = gtk_label_new(x01);
  spin_x01 = create_spin_button (-0.5, 0.5, 3, 0.250);     //legenda igual à anterior e igual nos próximos.
  s_x01 = create_scale_with_range (-0.5, 0.5, 3, 0.250);
  add_to_frames (v, vbox_m1, s_x01, spin_x01, l_x01, hbox_x01, 0., 0.);
  g_signal_connect (G_OBJECT(spin_x01), "changed", G_CALLBACK (spin_to_scale_value), s_x01);
  g_signal_connect (G_OBJECT(s_x01), "value-changed", G_CALLBACK (scale_to_spin_value), spin_x01);
  g_signal_connect (G_OBJECT(spin_x01), "changed", G_CALLBACK (ler_valor), &nx1);
  
  //Velocidade corpo1
  hbox_v01 = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 0);
  l_v01 = gtk_label_new(v01);
  spin_v01 = create_spin_button (-1.5, 1.5, 2, -0.6);
  s_v01 = create_scale_with_range (-1.5, 1.5, 2, -0.6);
  add_to_frames (v, vbox_m1, s_v01, spin_v01, l_v01, hbox_v01, 0., 0.);
  g_signal_connect (G_OBJECT(spin_v01), "changed", G_CALLBACK (spin_to_scale_value), s_v01);
  g_signal_connect (G_OBJECT(s_v01), "value-changed", G_CALLBACK (scale_to_spin_value), spin_v01);
  g_signal_connect (G_OBJECT(spin_v01), "changed", G_CALLBACK (ler_valor), &nv1);
  
  //scales , labels e spinbutton corpo 2
  //Massa corpo2
  hbox_m2 = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 0);
  l_m2 = gtk_label_new(massa2);
  spin_m2 = create_spin_button (1., 5., 2, 4.);
  s_m2 = create_scale_with_range (1., 5., 2, 4.);
  add_to_frames (v, vbox_m2, s_m2, spin_m2, l_m2, hbox_m2, 0., 0.);
  g_signal_connect (G_OBJECT(spin_m2), "changed", G_CALLBACK (spin_to_scale_value), s_m2);
  g_signal_connect (G_OBJECT(s_m2), "value-changed", G_CALLBACK (scale_to_spin_value), spin_m2);
  g_signal_connect (G_OBJECT(spin_m2), "changed", G_CALLBACK (ler_valor), &nm2);
  
  //Posição corpo2
  hbox_x02 = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 0);
  l_x02 = gtk_label_new(x02);
  spin_x02 = create_spin_button (-0.5, 0.5, 3, 0.2);
  s_x02 = create_scale_with_range (-0.5, 0.5, 3, 0.2);
  add_to_frames (v, vbox_m2, s_x02, spin_x02, l_x02, hbox_x02, 0., 0.);
  g_signal_connect (G_OBJECT(spin_x02), "changed", G_CALLBACK (spin_to_scale_value), s_x02);
  g_signal_connect (G_OBJECT(s_x02), "value-changed", G_CALLBACK (scale_to_spin_value), spin_x02);
  g_signal_connect (G_OBJECT(spin_x02), "changed", G_CALLBACK (ler_valor), &nx2);
  
  //Velocidade corpo2
  hbox_v02 = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 0);
  l_v02 = gtk_label_new(v02);
  spin_v02 = create_spin_button (-1.5, 1.5, 2, 0.70);
  s_v02 = create_scale_with_range (-1.5, 1.5, 2, 0.70);
  add_to_frames (v, vbox_m2, s_v02, spin_v02, l_v02, hbox_v02, 0., 0.);
  g_signal_connect (G_OBJECT(spin_v02), "changed", G_CALLBACK (spin_to_scale_value), s_v02);
  g_signal_connect (G_OBJECT(s_v02), "value-changed", G_CALLBACK (scale_to_spin_value), spin_v02);
  g_signal_connect (G_OBJECT(spin_v02), "changed", G_CALLBACK (ler_valor), &nv2);
  
  //scales, labels e spinbutton roldana e molas
  //Massa roldana
  hbox_mr = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 0);
  l_mr = gtk_label_new(massar);
  spin_mr = create_spin_button (1., 5., 2, 2.);
  s_mr = create_scale_with_range (1., 5., 2, 2.);
  sprintf (str, "Roldana");
  add_to_frames (str, vbox_m3, s_mr, spin_mr, l_mr, hbox_mr, 0.5, 0.5);
  g_signal_connect (G_OBJECT(spin_mr), "changed", G_CALLBACK (spin_to_scale_value), s_mr);
  g_signal_connect (G_OBJECT(s_mr), "value-changed", G_CALLBACK (scale_to_spin_value), spin_mr);
  g_signal_connect (G_OBJECT(spin_mr), "changed", G_CALLBACK (ler_valor), &nmr);
  
  //Coeficiente da mola1 k1
  hbox_k1 = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 0);
  l_molak1 = gtk_label_new(k1);
  spin_k1 = create_spin_button (70., 200., 2, 120.);
  s_molak1 = create_scale_with_range (70., 200., 2, 120.);
  sprintf (str, "Mola 1");
  add_to_frames (str, vbox_m3, s_molak1, spin_k1, l_molak1, hbox_k1, 0.5, 0.5);
  g_signal_connect (G_OBJECT(spin_k1), "changed", G_CALLBACK (spin_to_scale_value), s_molak1);
  g_signal_connect (G_OBJECT(s_molak1), "value-changed", G_CALLBACK (scale_to_spin_value), spin_k1);
  g_signal_connect (G_OBJECT(spin_k1), "changed", G_CALLBACK (ler_valor), &nk1);

  //coeficiente da mola2 k2
  hbox_k2 = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 0);
  l_molak2 = gtk_label_new(k2);
  spin_k2 = create_spin_button (70., 200., 2, 120.);
  s_molak2 = create_scale_with_range (70., 200., 2, 120.);
  sprintf (str, "Mola 2");
  add_to_frames (str, vbox_m3, s_molak2, spin_k2, l_molak2, hbox_k2, 0.5, 0.5);
  g_signal_connect (G_OBJECT(spin_k2), "changed", G_CALLBACK (spin_to_scale_value), s_molak2);
  g_signal_connect (G_OBJECT(s_molak2), "value-changed", G_CALLBACK (scale_to_spin_value), spin_k2);
  g_signal_connect (G_OBJECT(spin_k2), "changed", G_CALLBACK (ler_valor), &nk2);


  
  
  //Box vertical à direita e conteúdo

  vbox_drt1 = gtk_box_new (GTK_ORIENTATION_VERTICAL, 0);
  gtk_box_pack_start (GTK_BOX(hbox1), vbox_drt1, FALSE, TRUE, 0);
  gtk_box_set_homogeneous (GTK_BOX(vbox_drt1), TRUE);

  frame_drt = gtk_frame_new ("Gráficos");
  gtk_box_pack_start (GTK_BOX(vbox_drt1), frame_drt, TRUE, TRUE, 0);
  gtk_widget_set_size_request (GTK_WIDGET(frame_drt), 690 , 1000);
  gtk_frame_set_label_align (GTK_FRAME(frame_drt), 0.5, 0.5);

  vbox_drt2 = gtk_box_new (GTK_ORIENTATION_VERTICAL, 5);
  gtk_container_add (GTK_CONTAINER(frame_drt), vbox_drt2);
  gtk_box_set_homogeneous (GTK_BOX(vbox_drt2), TRUE);

  //Gráfico 1

  frame_graf1 = gtk_frame_new ("x(t)");
  gtk_box_pack_start (GTK_BOX(vbox_drt2), frame_graf1, TRUE, TRUE, 0);
  gtk_frame_set_label_align (GTK_FRAME(frame_graf1), 0.025, 0.5);

  vbox_graf1 = gtk_box_new (GTK_ORIENTATION_VERTICAL, 0);
  gtk_container_add (GTK_CONTAINER(frame_graf1), vbox_graf1);

  hbox0 = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 0);
  gtk_box_pack_start (GTK_BOX(vbox_graf1), hbox0, FALSE, TRUE, 0);
  separator = gtk_separator_new (GTK_ORIENTATION_HORIZONTAL);
  gtk_box_pack_start (GTK_BOX(vbox_graf1), separator, FALSE, TRUE, 2);
  
  darea_graf1 = gtk_drawing_area_new();
  gtk_box_pack_start (GTK_BOX(vbox_graf1), darea_graf1, TRUE, TRUE, 0);
  g_signal_connect (G_OBJECT(darea_graf1), "draw", G_CALLBACK(graf1_drawing), NULL);
  g_timeout_add (1, (GSourceFunc) time_handler, darea_graf1);

  label = gtk_label_new ("Escala x:");
  gtk_box_pack_start (GTK_BOX(hbox0), label, FALSE, TRUE, 0);

  scale_1escalax = create_scale_with_range (1., 4.5, 2, 3.);
  gtk_box_pack_start (GTK_BOX(hbox0), scale_1escalax, TRUE, TRUE, 0);

  label = gtk_label_new ("Escala y:");
  gtk_box_pack_start (GTK_BOX(hbox0), label, FALSE, TRUE, 0);
  
  scale_1escalay = create_scale_with_range (0.75, 10., 2, 3.5);
  gtk_box_pack_start (GTK_BOX(hbox0), scale_1escalay, TRUE, TRUE, 0);
  

  //Gráfico 2

  frame_graf2 = gtk_frame_new ("v(t)");
  gtk_box_pack_start (GTK_BOX(vbox_drt2), frame_graf2, TRUE, TRUE, 0);
  gtk_frame_set_label_align (GTK_FRAME(frame_graf2), 0.025, 0.5);

  vbox_graf2 = gtk_box_new (GTK_ORIENTATION_VERTICAL, 0);
  gtk_container_add (GTK_CONTAINER(frame_graf2), vbox_graf2);

  hbox0 = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 0);
  gtk_box_pack_start (GTK_BOX(vbox_graf2), hbox0, FALSE, TRUE, 0);
  separator = gtk_separator_new (GTK_ORIENTATION_HORIZONTAL);
  gtk_box_pack_start (GTK_BOX(vbox_graf2), separator, FALSE, TRUE, 2);
  
  darea_graf2 = gtk_drawing_area_new();
  gtk_box_pack_start (GTK_BOX(vbox_graf2), darea_graf2, TRUE, TRUE, 0);
  g_signal_connect (G_OBJECT(darea_graf2), "draw", G_CALLBACK(graf2_drawing), NULL);
  g_timeout_add (1, (GSourceFunc) time_handler, darea_graf2);

  label = gtk_label_new ("Escala x:");
  gtk_box_pack_start (GTK_BOX(hbox0), label, FALSE, TRUE, 0);

  scale_2escalax = create_scale_with_range (1., 4.5, 2, 3.);
  gtk_box_pack_start (GTK_BOX(hbox0), scale_2escalax, TRUE, TRUE, 0);

  label = gtk_label_new ("Escala y:");
  gtk_box_pack_start (GTK_BOX(hbox0), label, FALSE, TRUE, 0);

  scale_2escalay = create_scale_with_range (0.75, 8., 2, 2.);
  gtk_box_pack_start (GTK_BOX(hbox0), scale_2escalay, TRUE, TRUE, 0);

  //Gráfico 3

  frame_graf3 = gtk_frame_new ("Roldana");
  gtk_box_pack_start (GTK_BOX(vbox_drt2), frame_graf3, TRUE, TRUE, 0);
  gtk_frame_set_label_align (GTK_FRAME(frame_graf3), 0.005, 0.5);

  vbox_graf3 = gtk_box_new (GTK_ORIENTATION_VERTICAL, 0);
  gtk_container_add (GTK_CONTAINER(frame_graf3), vbox_graf3);

  hbox0 = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 0);
  gtk_box_pack_start (GTK_BOX(vbox_graf3), hbox0, FALSE, TRUE, 0);
  gtk_box_set_homogeneous (GTK_BOX(hbox0), FALSE);
  separator = gtk_separator_new (GTK_ORIENTATION_HORIZONTAL);
  gtk_box_pack_start (GTK_BOX(vbox_graf3), separator, FALSE, TRUE, 2);
  
  darea_graf3 = gtk_drawing_area_new();
  gtk_box_pack_start (GTK_BOX(vbox_graf3), darea_graf3, TRUE, TRUE, 0);
  g_signal_connect (G_OBJECT(darea_graf3), "draw", G_CALLBACK(graf3_drawing), NULL);
  g_timeout_add (1, (GSourceFunc) time_handler, darea_graf3);

  label = gtk_label_new ("Escala x:");
  gtk_box_pack_start (GTK_BOX(hbox0), label, FALSE, TRUE, 0);

  scale_3escalax = create_scale_with_range (1., 6., 2, 3.);
  gtk_box_pack_start (GTK_BOX(hbox0), scale_3escalax, TRUE, TRUE, 0);
  g_object_set(scale_3escalax, "width-request", 145, NULL);

  label = gtk_label_new ("Escala y:");
  gtk_box_pack_start (GTK_BOX(hbox0), label, FALSE, TRUE, 0);

  scale_3escalay = create_scale_with_range (0.75, 10., 2, 3.);
  gtk_box_pack_start (GTK_BOX(hbox0), scale_3escalay, TRUE, TRUE, 0);
  g_object_set(scale_3escalay, "width-request", 145, NULL);

  combobox = gtk_combo_box_text_new ();
  gtk_box_pack_start (GTK_BOX(hbox0), combobox, TRUE, TRUE, 0);
  gtk_combo_box_text_insert (GTK_COMBO_BOX_TEXT(combobox), 0, NULL, "Ângulo");
  gtk_combo_box_text_insert (GTK_COMBO_BOX_TEXT(combobox), 1, NULL, "Velocidade Ângular");
  gtk_combo_box_text_insert (GTK_COMBO_BOX_TEXT(combobox), 2, NULL, "Veloc. Ângular em função do Ângulo");
  gtk_combo_box_set_active (GTK_COMBO_BOX(combobox), 0);

    
  gtk_widget_show_all (mainwindow);
  gtk_main ();
  
  return 0;
}

//Funções usadas

void get_screen_size ()
{
  GdkDisplay   *display ;
  GdkMonitor   *monitor ;

  display = gdk_display_get_default ();
  monitor = gdk_display_get_primary_monitor (display);
  gdk_monitor_get_geometry (monitor, &geom);
}

GtkWidget* create_scale_with_range (gdouble min, gdouble max, gint digits, gdouble value)
{
  GtkWidget *scale;
  
  scale = gtk_scale_new_with_range (GTK_ORIENTATION_HORIZONTAL, min, max, 1);
  gtk_scale_set_digits (GTK_SCALE(scale), digits);
  gtk_scale_set_draw_value (GTK_SCALE(scale), FALSE);
  gtk_range_set_value (GTK_RANGE(scale), value);

  return scale;
}

GtkWidget* create_spin_button (gdouble min, gdouble max, gint digits, gdouble value)
{
  GtkWidget      *spinButton ;
  GtkAdjustment  *adj1;

  adj1 = (GtkAdjustment *) gtk_adjustment_new (value, min, max, 0.1, 0.25, 0);
  spinButton = gtk_spin_button_new (adj1, 1, 0);
  gtk_spin_button_set_numeric (GTK_SPIN_BUTTON(spinButton), TRUE);
  gtk_spin_button_set_digits (GTK_SPIN_BUTTON(spinButton), digits);
  gtk_widget_set_size_request (spinButton, 10, 10);

  return spinButton;
}

void spin_to_scale_value (GtkWidget *spin, gpointer *scale)
{
  gdouble spinvalue;
  
  spinvalue = gtk_spin_button_get_value (GTK_SPIN_BUTTON(spin));
  gtk_range_set_value (GTK_RANGE(scale), spinvalue);
}

void scale_to_spin_value (GtkWidget *scale, gpointer *spin)
{
  gdouble scalevalue;
  
  scalevalue = gtk_range_get_value (GTK_RANGE(scale));
  gtk_spin_button_set_value (GTK_SPIN_BUTTON(spin), scalevalue);
}

void ler_valor (GtkWidget *spin, gdouble *data)
{
  *data = gtk_spin_button_get_value (GTK_SPIN_BUTTON(spin));
}

gboolean time_handler (GtkWidget *widget)
{  
  if ((!GTK_IS_WIDGET(widget)) || (!gtk_widget_get_window (widget)))
    return FALSE;

  gtk_widget_queue_draw(widget);

  return TRUE;
}

GtkWidget* create_toggle_button ()
{
  GtkWidget *TB;
  
  TB = gtk_toggle_button_new ();
  gtk_widget_set_size_request (TB, 35, 35);
  gtk_toggle_button_set_active (GTK_TOGGLE_BUTTON(TB), FALSE);

  return TB;
}

void tb_click (GtkWidget *toggle_button, gpointer *darea)
{
  GdkPixbuf *pixbuf;
  GtkWidget *image;

  if((gtk_toggle_button_get_active (GTK_TOGGLE_BUTTON(toggle_button))))
    {
      pixbuf = gdk_pixbuf_new_from_file ("Imagens/pause_icon.png", NULL);
      image = gtk_image_new_from_pixbuf (pixbuf);
      g_object_unref (GDK_PIXBUF(pixbuf));

      gtk_button_set_image (GTK_BUTTON(toggle_button), image);
      
      AndaPara = 1;
      
      gtk_widget_set_sensitive (GTK_WIDGET(spin_x01), FALSE);
      gtk_widget_set_sensitive (GTK_WIDGET(s_x01), FALSE);
      gtk_widget_set_sensitive (GTK_WIDGET(spin_v01), FALSE);
      gtk_widget_set_sensitive (GTK_WIDGET(s_v01), FALSE);
      gtk_widget_set_sensitive (GTK_WIDGET(spin_x02), FALSE);
      gtk_widget_set_sensitive (GTK_WIDGET(s_x02), FALSE);
      gtk_widget_set_sensitive (GTK_WIDGET(spin_v02), FALSE);
      gtk_widget_set_sensitive (GTK_WIDGET(s_v02), FALSE);
    }
  else
    {
      pixbuf = gdk_pixbuf_new_from_file ("Imagens/play_icon.png", NULL);
      image = gtk_image_new_from_pixbuf (pixbuf);
      g_object_unref (GDK_PIXBUF(pixbuf));

      gtk_button_set_image (GTK_BUTTON(toggle_button), image);
      
      AndaPara = 0;
    }
}

void b_restart (GtkWidget *button, gpointer *data)
{
  gtk_toggle_button_set_active (GTK_TOGGLE_BUTTON(TB_start), FALSE);
  ler_valor (spin_x01, &nx1);
  ler_valor (spin_x02, &nx2);
  ler_valor (spin_v01, &nv1);
  ler_valor (spin_v02, &nv2);
  gtk_widget_set_sensitive (GTK_WIDGET(spin_x01), TRUE);
  gtk_widget_set_sensitive (GTK_WIDGET(s_x01), TRUE);
  gtk_widget_set_sensitive (GTK_WIDGET(spin_v01), TRUE);
  gtk_widget_set_sensitive (GTK_WIDGET(s_v01), TRUE);
  gtk_widget_set_sensitive (GTK_WIDGET(spin_x02), TRUE);
  gtk_widget_set_sensitive (GTK_WIDGET(s_x02), TRUE);
  gtk_widget_set_sensitive (GTK_WIDGET(spin_v02), TRUE);
  gtk_widget_set_sensitive (GTK_WIDGET(s_v02), TRUE);
  ponto = 0;
}

//função para colocar numa frame

void add_to_frames (gchar *str, GtkWidget *vbox, GtkWidget *scale, GtkWidget *spin, GtkWidget *label, GtkWidget *hbox, gfloat xalign, gfloat yalign)
{
 frame = gtk_frame_new (str);
 gtk_box_pack_start (GTK_BOX(vbox), frame, FALSE, FALSE, 3);
 gtk_frame_set_label_align (GTK_FRAME(frame), xalign, yalign);

 vbox0 = gtk_box_new (GTK_ORIENTATION_VERTICAL, 0);
 gtk_container_add (GTK_CONTAINER(frame), vbox0);

 gtk_box_pack_start (GTK_BOX(vbox0), hbox, FALSE, FALSE, 7);

 gtk_box_pack_start (GTK_BOX(hbox), label, FALSE, FALSE, 10);

 gtk_box_pack_start (GTK_BOX(hbox), spin, FALSE, FALSE, 0);

 gtk_box_pack_start (GTK_BOX(vbox0), scale, FALSE, FALSE, 7);
}

gboolean simulation_drawing (GtkWidget  *darea, cairo_t *cr, gpointer data)
{      
  gchar    texto[128] ;
  GtkAllocation  alloc1 ;
  int i;
  gdouble deltax1 = ((gdouble) nx1)*100, deltax2 = ((gdouble) nx2)*100;
  gint raio_r = 38;

  gtk_widget_get_allocation (darea, &alloc1);

  if (AndaPara == 1)
    {
      if(ponto == 0)
        {
	  posicoes_m1[ponto] = nx1*50;
	  posicoes_m2[ponto] = nx2*50;
	  velocidades_m1[ponto] = nv1*18;
	  velocidades_m2[ponto] = nv2*18;
	  angulo_r [ponto] = teta*26;
	  velocidade_angular_r [ponto] = v_ang*10;
	  ponto++;
        }
      
      for (int xxx = 0 ; xxx < 1000 ; ++xxx)
	{
	  nv1 = nv1 - (((nk1+nk2)*dt*nx1)/(nm1+(nmr/2))) - (nk2*nx2*dt)/(nm1+(nmr/2));
	  nv2 = nv2 - ((nk2*dt*nx1)/nm2) - ((nk2*dt*nx2)/nm2);
       
	  nx1 = nx1 + nv1*dt;
	  nx2 = nx2 + nv2*dt;

	  teta = deltax1/raio_r;
	  v_ang = (nv1*50)/raio_r;
	}
      // printf("x1: %.2lf x2: %.2lf v1: %.2lf v2: %.2lf m1: %.2lf v_ang: %.2lf\n", nx1, nx2, nv1, nv2, nm1, v_ang);

      if (ponto > 599)
        {
	  --ponto;
	  for (i=1 ; i < 600 ; ++i)
            {
	      posicoes_m1 [i-1] = posicoes_m1 [i];
	      posicoes_m2 [i-1] = posicoes_m2 [i];
	      velocidades_m1[i-1] = velocidades_m1[i];
	      velocidades_m2[i-1] = velocidades_m2[i];
	      angulo_r [i-1] = angulo_r [i];
	      velocidade_angular_r [i-1] = velocidade_angular_r [i];
            }
        }

      posicoes_m1[ponto] = nx1*50;
      posicoes_m2[ponto] = nx2*50;
      velocidades_m1[ponto] = nv1*18;
      velocidades_m2[ponto] = nv2*18;
      angulo_r [ponto] = teta*26;
      velocidade_angular_r [ponto] = v_ang*10;
      ++ponto;
    }
  
  // Linhas chão
  gdouble pos_parede = 100.;
   
  cairo_set_source_rgb (cr, 0., 0., 0.);
  cairo_set_line_width (cr, 6.0);
  cairo_move_to (cr, pos_parede, 0);
  cairo_line_to (cr, pos_parede, 90);
  cairo_move_to (cr, 0, 90);
  cairo_line_to (cr, 900, 90);
  cairo_move_to (cr, 898, 87);
  cairo_line_to (cr, 898, 565);
  cairo_stroke(cr);

  //corpo 1
  double posm1 = 350 + ((gdouble) nx1)*100;
  
  cairo_set_source_rgb (cr, r1, g1, b1);
  cairo_set_line_width (cr, 1.0);
  cairo_rectangle (cr, posm1, 22, 120, 60);
  cairo_fill (cr);
  cairo_move_to (cr, posm1+43, 70);
  cairo_select_font_face (cr, "Courier", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
  cairo_set_font_size (cr, 55);
  cairo_set_source_rgb (cr, 1., 1., 1.);
  strcpy (texto, "1");
  cairo_show_text (cr, texto);
  cairo_stroke (cr);

  //corpo 2
  double posm2 = 360 + ((gdouble) nx2)*100 + ((gdouble) nx1)*100;
  
  cairo_set_source_rgb (cr, r2, g2, b2);
  cairo_set_line_width (cr, 1.0);
  cairo_rectangle (cr, 995, posm2, 110, 40);
  cairo_fill (cr);
  cairo_move_to (cr, 1036, posm2+34);
  cairo_select_font_face (cr, "Courier", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
  cairo_set_font_size (cr, 47);
  cairo_set_source_rgb (cr, 1., 1., 1.);
  strcpy (texto, "2");
  cairo_show_text (cr, texto);
  cairo_stroke (cr);

  //Roldana
  gint posx_r = 1010, posy_r = 90;

  teta = deltax1/raio_r;
  
  cairo_set_source_rgb (cr, r3, g3, b3);
  cairo_set_line_width (cr, 4.0);
  cairo_arc (cr, posx_r, posy_r, raio_r, 0, 2. * M_PI);
  cairo_stroke (cr);

  cairo_set_line_width (cr, 3.0);
  cairo_move_to (cr, posx_r + sin(teta)*raio_r, posy_r - cos(teta)*raio_r);
  cairo_line_to (cr, posx_r - sin(teta)*raio_r, posy_r + cos(teta)*raio_r);
  cairo_stroke(cr);
  
  // Apoio roldana

  cairo_set_source_rgb (cr, 0., 0., 0.);
  cairo_set_line_width (cr, 10.0);
  cairo_move_to (cr, 885, 190);
  cairo_line_to (cr, posx_r, posy_r);
  cairo_stroke(cr);
  
  cairo_set_source_rgb (cr, 0., 0., 0.);
  cairo_set_line_width (cr, 1.0);
  cairo_arc (cr, posx_r, posy_r, 5.0, 0, 2. * M_PI);
  cairo_fill (cr);
  cairo_stroke (cr);

  //Fio de ligação m1 e m2
  double yfio = 190 + ((gdouble) nx1)*100;

  cairo_set_source_rgb (cr, 0., 0., 0.);
  cairo_set_line_width (cr, 2.0);
  cairo_move_to (cr, posm1 + 120, 52);
  cairo_line_to (cr, posx_r, 52);
  cairo_move_to (cr, posx_r + raio_r, posy_r);
  cairo_line_to (cr, posx_r + raio_r, yfio);
  cairo_move_to (cr, posx_r, posy_r - raio_r);
  cairo_set_line_width (cr, 3.0);
  cairo_arc (cr, posx_r, posy_r, raio_r, -0.5 * M_PI, 0);
  cairo_stroke (cr);

  //Mola 1
  cairo_set_source_rgb (cr, 0., 0., 0.);
  cairo_set_line_width (cr, 3.);
  
  gint y111 = 22, y0 = 52 , y22 = 82;
  gdouble xmola1_i = pos_parede + 20, xmola1_f = posm1 - 20;
  gdouble length1 = (xmola1_f - xmola1_i)/12;

  gdouble x1 = xmola1_i+length1;
  gdouble x2 = xmola1_i+(2*length1);
  gdouble x3 = xmola1_i+(3*length1);
  gdouble x4 = xmola1_i+(4*length1);
  gdouble x5 = xmola1_i+(5*length1);
  gdouble x6 = xmola1_i+(6*length1);
  gdouble x7 = xmola1_i+(7*length1);
  gdouble x8 = xmola1_i+(8*length1);
  gdouble x9 = xmola1_i+(9*length1);
  gdouble x10 = xmola1_i+(10*length1);
  gdouble x11 = xmola1_i+(11*length1);
  gdouble x12 = xmola1_i+(12*length1);

  cairo_move_to(cr, pos_parede, y0);
  cairo_line_to (cr, xmola1_i, y0);
  cairo_line_to (cr, x1, y111);
  cairo_line_to (cr, x2, y22);
  cairo_line_to (cr, x3, y111);
  cairo_line_to (cr, x4, y22);
  cairo_line_to (cr, x5, y111);
  cairo_line_to (cr, x6, y22);
  cairo_line_to (cr, x7, y111);
  cairo_line_to (cr, x8, y22);
  cairo_line_to (cr, x9, y111);
  cairo_line_to (cr, x10, y22);
  cairo_line_to (cr, x11, y111);
  cairo_line_to (cr, x12, y0);
  cairo_line_to (cr, posm1,y0);
  cairo_stroke (cr);

  //Mola 2
  cairo_set_source_rgb (cr, 0., 0., 0.);
  cairo_set_line_width (cr, 3.);
  
  gint x0 = posx_r + raio_r , x111 = x0 - 30, x22 = x0 + 30;
  gdouble ymola2_i = yfio + 10, ymola2_f = posm2 - 20;
  gdouble length2 = (ymola2_f - ymola2_i)/12;

  gdouble y1 = ymola2_i+length2;
  gdouble y2 = ymola2_i+(2*length2);
  gdouble y3 = ymola2_i+(3*length2);
  gdouble y4 = ymola2_i+(4*length2);
  gdouble y5 = ymola2_i+(5*length2);
  gdouble y6 = ymola2_i+(6*length2);
  gdouble y7 = ymola2_i+(7*length2);
  gdouble y8 = ymola2_i+(8*length2);
  gdouble y9 = ymola2_i+(9*length2);
  gdouble y10 = ymola2_i+(10*length2);
  gdouble y11 = ymola2_i+(11*length2);
  gdouble y12 = ymola2_i+(12*length2);

  cairo_move_to(cr, x0, yfio);
  cairo_line_to (cr, x0, ymola2_i);
  cairo_line_to (cr, x111, y1);
  cairo_line_to (cr, x22, y2);
  cairo_line_to (cr, x111, y3);
  cairo_line_to (cr, x22, y4);
  cairo_line_to (cr, x111, y5);
  cairo_line_to (cr, x22, y6);
  cairo_line_to (cr, x111, y7);
  cairo_line_to (cr, x22, y8);
  cairo_line_to (cr, x111, y9);
  cairo_line_to (cr, x22, y10);
  cairo_line_to (cr, x111, y11);
  cairo_line_to (cr, x0, y12);
  cairo_line_to (cr, x0, posm2);
  cairo_stroke (cr);

  //Mostrar vetores

  if(gtk_toggle_button_get_active (GTK_TOGGLE_BUTTON(show_vect)))
    {
      //Vetor velocidade m1
      cairo_set_source_rgb (cr, r4, g4, b4);
      cairo_set_line_width (cr, 5.0);
      cairo_arc (cr, posm1 + 60, 52, 3., 0, 2 * M_PI);
      cairo_move_to (cr, posm1 + 60, 52);
      cairo_line_to (cr, posm1 + 60 + nv1*unidade_veloc, 52);
      cairo_stroke (cr);
      cairo_set_font_size (cr, 28);
      strcpy (texto, "v");
      cairo_move_to (cr, posm1 + 51, 41);
      cairo_show_text (cr, texto);
      if (nv1*unidade_veloc > 0)
	{
	  cairo_set_line_width (cr, 4.0);
	  cairo_move_to (cr, posm1 + 53 + nv1*unidade_veloc, 45);
	  cairo_line_to (cr, posm1 + 60 + nv1*unidade_veloc, 52);
	  cairo_line_to (cr, posm1 + 53 + nv1*unidade_veloc, 59);
	}
      if (nv1*unidade_veloc < 0)
	{
	  cairo_set_line_width (cr, 4.0);
	  cairo_move_to (cr, posm1 + 67 + nv1*unidade_veloc, 45);
	  cairo_line_to (cr, posm1 + 60 + nv1*unidade_veloc, 52);
	  cairo_line_to (cr, posm1 + 67 + nv1*unidade_veloc, 59);
	}
      cairo_stroke (cr);

      //Vetor posição m1
      cairo_set_source_rgb (cr, r4, g4, b4);
      cairo_set_line_width (cr, 5.0);
      cairo_arc (cr, 410, 10, 3., 0, 2 * M_PI);
      cairo_move_to (cr, 410, 10);
      cairo_line_to (cr, 410 + deltax1 , 10);
      cairo_stroke (cr);
      cairo_set_font_size (cr, 28);
      strcpy (texto, "x");
      cairo_move_to (cr, 401, 115);
      cairo_show_text (cr, texto);
      if (deltax1 > 0)
	{
	  cairo_set_line_width (cr, 4.0);
	  cairo_move_to (cr, 403 + deltax1, 3);
	  cairo_line_to (cr, 410 + deltax1, 10);
	  cairo_line_to (cr, 403 + deltax1, 17);
	}
      if (deltax1 < 0)
	{
	  cairo_set_line_width (cr, 4.0);
	  cairo_move_to (cr, 417 + deltax1, 3);
	  cairo_line_to (cr, 410 + deltax1, 10);
	  cairo_line_to (cr, 417 + deltax1, 17);
	}
      cairo_stroke (cr);

      //Tracejado de referência do ponto de equilíbrio m1
      gint dy=5;
      cairo_set_line_width (cr, 2.);
      cairo_set_source_rgb (cr, r4, g4, b4);
      for (i=0 ; i<9 ; ++i)
	{
	  cairo_move_to (cr, 410, 10 + 2*i*dy);
	  cairo_line_to (cr, 410, 10 + (2*i+1)*dy);
	  cairo_stroke (cr);
	}

      //Vetor velocidade m2
      cairo_set_source_rgb (cr, r4, g4, b4);
      cairo_set_line_width (cr, 5.0);
      cairo_arc (cr, 1050, posm2 + 20, 3., 0, 2 * M_PI);
      cairo_move_to (cr, 1050, posm2 + 20);
      cairo_line_to (cr, 1050, posm2 + 20 + nv2*unidade_veloc);
      cairo_stroke (cr);
      cairo_set_font_size (cr, 28);
      strcpy (texto, "v");
      cairo_move_to (cr, 1060, posm2 + 25);
      cairo_show_text (cr, texto);
      if (nv2*unidade_veloc > 0)
	{
	  cairo_set_line_width (cr, 4.0);
	  cairo_move_to (cr, 1043, posm2 + 13 + nv2*unidade_veloc);
	  cairo_line_to (cr, 1050, posm2 + 20 + nv2*unidade_veloc);
	  cairo_line_to (cr, 1057, posm2 + 13 + nv2*unidade_veloc);
	}
      if (nv2*unidade_veloc < 0)
	{
	  cairo_set_line_width (cr, 4.0);
	  cairo_move_to (cr, 1043, posm2 + 27 + nv2*unidade_veloc);
	  cairo_line_to (cr, 1050, posm2 + 20 + nv2*unidade_veloc);
	  cairo_line_to (cr, 1057, posm2 + 27 + nv2*unidade_veloc);
	}
      cairo_stroke (cr);

      //Vetor posição m2
      cairo_set_source_rgb (cr, r4, g4, b4);
      cairo_set_line_width (cr, 5.0);
      cairo_arc (cr, 1125, deltax1 + 380, 3., 0, 2 * M_PI);
      cairo_move_to (cr, 1125, deltax1 + 380);
      cairo_line_to (cr, 1125, deltax2 + deltax1 + 380);
      cairo_stroke (cr);
      cairo_set_font_size (cr, 28);
      strcpy (texto, "x");
      cairo_move_to (cr, 1135, deltax1 + 386);
      cairo_show_text (cr, texto);
      if (deltax2 > 0)
	{
	  cairo_set_line_width (cr, 4.0);
	  cairo_move_to (cr, 1132, deltax2 + deltax1 + 373);
	  cairo_line_to (cr, 1125, deltax2 + deltax1 + 380);
	  cairo_line_to (cr, 1118, deltax2 + deltax1 + 373);
	}
      if (deltax2 < 0)
	{
	  cairo_set_line_width (cr, 4.0);
	  cairo_move_to (cr, 1132, deltax2 + deltax1 + 387);
	  cairo_line_to (cr, 1125, deltax2 + deltax1 + 380);
	  cairo_line_to (cr, 1118, deltax2 + deltax1 + 387);
	}
      cairo_stroke (cr);

      //Tracejado de referência do ponto de equilíbrio m2
      gint dx=5;
      cairo_set_line_width (cr, 2.);
      cairo_set_source_rgb (cr, r4, g4, b4);
      for (i=0 ; i<15 ; ++i)
	{
	  cairo_move_to (cr, 980 + 2*i*dx, deltax1 + 380);
	  cairo_line_to (cr, 980 + (2*i+1)*dx, deltax1 + 380);
	  cairo_stroke (cr);
	}

      //Roldana
      cairo_set_source_rgb (cr, r4, g4, b4);
      cairo_set_line_width (cr, 3.0);
      cairo_arc (cr, posx_r, posy_r - 19, 1., 0, 2 * M_PI);
      cairo_stroke (cr);

      if(teta > 0)
	{
	  cairo_set_line_width (cr, 2.0);
	  cairo_arc (cr, posx_r, posy_r, 19., - 0.5 * M_PI, teta - 0.5 * M_PI);     
	  cairo_stroke (cr);
	}
      
      if(teta < 0)
	{
	  cairo_set_line_width (cr, 2.0);
	  cairo_arc (cr, posx_r, posy_r, 19., teta - 0.5 * M_PI, - 0.5 * M_PI);     
	  cairo_stroke (cr);
	}      
    }
  
  return TRUE;
}

gboolean graf1_drawing (GtkWidget  *darea, cairo_t *cr, gpointer data)
{
  gchar    texto[128];
  GtkAllocation  alloc1;
  int i;

  gtk_widget_get_allocation (darea, &alloc1);
  
  //Eixo dos y
  cairo_set_line_width (cr, 2.);
  cairo_set_source_rgb (cr, 0., 0., 0.);
  cairo_move_to (cr, 22, 5);
  cairo_line_to (cr, 22, 270);
  cairo_move_to (cr, 28, 12);
  cairo_line_to (cr, 22, 5);
  cairo_line_to (cr, 16, 12);
  cairo_set_font_size (cr, 14);
  strcpy (texto, "x (m)");
  cairo_move_to (cr, 28, 25);
  cairo_show_text (cr, texto);
  cairo_stroke (cr);

  //Eixo dos x
  cairo_set_line_width (cr, 2.);
  cairo_set_source_rgb (cr, 0., 0., 0.);
  cairo_move_to (cr, 7, 136);
  cairo_line_to (cr, 650, 136);
  cairo_move_to (cr, 643, 142);
  cairo_line_to (cr, 650, 136);
  cairo_line_to (cr, 643, 130);
  cairo_set_font_size (cr, 14);
  strcpy (texto, "t (s)");
  cairo_move_to (cr, 635, 160);
  cairo_show_text (cr, texto);
  cairo_stroke (cr);
       
  //legenda  
  cairo_set_line_width (cr, 3.);
  cairo_set_source_rgb (cr, r1, g1, b1);
  cairo_move_to (cr, 575, 10);
  cairo_line_to (cr, 600, 10);
  cairo_set_font_size (cr, 14);
  strcpy (texto, "Corpo 1");
  cairo_move_to (cr, 605, 15);
  cairo_show_text (cr, texto);
  cairo_stroke (cr);

  cairo_set_line_width (cr, 3.);
  cairo_set_source_rgb (cr, r2, g2, b2);
  cairo_move_to (cr, 575, 22);
  cairo_line_to (cr, 600, 22);
  cairo_set_font_size (cr, 14);
  strcpy (texto, "Corpo 2");
  cairo_move_to (cr, 605, 28);
  cairo_show_text (cr, texto);
  cairo_stroke (cr);

  //tracejado de referência
  gint dy=5;
  cairo_set_line_width (cr, 1.);
  cairo_set_source_rgb (cr, 0., 0., 0.);
  for (i=0 ; i<22 ; ++i)
    {
      cairo_move_to (cr, 562, 30 + 2*i*dy);
      cairo_line_to (cr, 562, 30 + (2*i+1)*dy);
      cairo_stroke (cr);
    }

  gdouble escalay = gtk_range_get_value (GTK_RANGE (scale_1escalay));
  gdouble escalax = gtk_range_get_value (GTK_RANGE (scale_1escalax));
  int j = (int) ( ponto - (500/escalax));
  
  if(j < 0)
    {
      j = 0;
    }

  //Corpo 1 graf pos
  cairo_set_line_width (cr, 3.);
  cairo_set_source_rgb (cr, r1, g1, b1);
  cairo_move_to(cr, 22, 136 - posicoes_m1[j] * escalay);
        
  for (i = j; i < ponto ; ++i)
    {
      cairo_line_to(cr, 22 + (i-j) * escalax * 1.08, 136 - posicoes_m1[i] * escalay);
    }
  
  cairo_stroke(cr);

  if (i > (i-j))
    {
      cairo_set_line_width (cr, 5.);
      cairo_arc (cr, 562, 136 - posicoes_m1[i-1] * escalay, 3., 0, 2. * M_PI);
      cairo_stroke (cr);
    }

  //Corpo 2 graf pos
  cairo_set_line_width (cr, 3.);
  cairo_set_source_rgb (cr, r2, g2, b2);
  cairo_move_to(cr, 22, 136 - posicoes_m2[(int) j] * escalay);
        
  for (i=j ; i < ponto ; ++i)
    {
      cairo_line_to(cr, 22 + (i-j) * escalax * 1.08, 136 - posicoes_m2[i] * escalay);
    }
  
  cairo_stroke(cr);

  if (i > (i-j))
    {
      cairo_set_line_width (cr, 5.);
      cairo_arc (cr, 562, 136 - posicoes_m2[i-1] * escalay, 3., 0, 2. * M_PI);
      cairo_stroke (cr);
    }
  
  //Valores eixo yy
  
  cairo_set_line_width (cr, 1.);
  cairo_set_source_rgb (cr, 0., 0., 0.);
  if ((136 - unidade_metr * escalay) > 30)
    {
      cairo_move_to (cr, 558, (136 - unidade_metr * escalay));
      cairo_line_to (cr, 566, (136 - unidade_metr * escalay));
      cairo_set_font_size (cr, escalay > 1 ? 11 : 11 * escalay);
      strcpy (texto, "1");
      cairo_move_to (cr, 570, (139 - unidade_metr *escalay));
      cairo_show_text (cr, texto);
    }
  if ((136 - (unidade_metr/2) * escalay) > 30)
    {
      cairo_move_to (cr, 558, (136 - (unidade_metr/2) * escalay));
      cairo_line_to (cr, 566, (136 - (unidade_metr/2) * escalay));
      cairo_set_font_size (cr, escalay > 1 ? 11 : 11 * escalay);
      strcpy (texto, "0.5");
      cairo_move_to (cr, 570, (139 - (unidade_metr/2) * escalay));
      cairo_show_text (cr, texto);
    }
  if ((136 - (unidade_metr/4) * escalay) > 30)
    {
      cairo_move_to (cr, 558, (136 - (unidade_metr/4) * escalay));
      cairo_line_to (cr, 566, (136 - (unidade_metr/4) * escalay));
      cairo_set_font_size (cr, escalay > 1 ? 11 : 11 * escalay);
      strcpy (texto, "0.25");
      cairo_move_to (cr, 570, (139 - (unidade_metr/4) * escalay));
      cairo_show_text (cr, texto);
    }
   if ((136 - (unidade_metr/4) * escalay) < 70)
    {
      cairo_move_to (cr, 558, (136 - (unidade_metr/6.666) * escalay));
      cairo_line_to (cr, 566, (136 - (unidade_metr/6.666) * escalay));
      cairo_set_font_size (cr, 11);
      strcpy (texto, "0.15");
      cairo_move_to (cr, 570, (139 - (unidade_metr/6.666) * escalay));
      cairo_show_text (cr, texto);
      cairo_move_to (cr, 558, (136 - (unidade_metr/20) * escalay));
      cairo_line_to (cr, 566, (136 - (unidade_metr/20) * escalay));
      cairo_set_font_size (cr, 11);
      strcpy (texto, "0.05");
      cairo_move_to (cr, 570, (139 - (unidade_metr/20) * escalay));
      cairo_show_text (cr, texto);     
    }
  cairo_stroke (cr);
  
  if ((136 + unidade_metr * escalay) < 245)
    {
      cairo_move_to (cr, 558, (136 + unidade_metr * escalay));
      cairo_line_to (cr, 566, (136 + unidade_metr * escalay));
      cairo_set_font_size (cr, escalay > 1 ? 11 : 11 * escalay);
      strcpy (texto, "-1");
      cairo_move_to (cr, 570, (139 + unidade_metr * escalay));
      cairo_show_text (cr, texto);
    }
  if ((136 + (unidade_metr/2) * escalay) < 245)
    {
      cairo_move_to (cr, 558, (136 + (unidade_metr/2) * escalay));
      cairo_line_to (cr, 566, (136 + (unidade_metr/2) * escalay));
      cairo_set_font_size (cr, escalay > 1 ? 11 : 11 * escalay);
      strcpy (texto, "-0.5");
      cairo_move_to (cr, 570, (139 + (unidade_metr/2) * escalay));
      cairo_show_text (cr, texto);
    }
  if ((136 + (unidade_metr/4) * escalay) < 245)
    {
      cairo_move_to (cr, 558, (136 + (unidade_metr/4) * escalay));
      cairo_line_to (cr, 566, (136 + (unidade_metr/4) * escalay));
      cairo_set_font_size (cr, escalay > 1 ? 11 : 11 * escalay);
      strcpy (texto, "-0.25");
      cairo_move_to (cr, 570, (139 + (unidade_metr/4) * escalay));
      cairo_show_text (cr, texto);
    }
   if ((136 + (unidade_metr/4) * escalay) > 202)
    {
      cairo_move_to (cr, 558, (136 + (unidade_metr/6.666) * escalay));
      cairo_line_to (cr, 566, (136 + (unidade_metr/6.666) * escalay));
      cairo_set_font_size (cr, 11);
      strcpy (texto, "-0.15");
      cairo_move_to (cr, 570, (139 + (unidade_metr/6.666) * escalay));
      cairo_show_text (cr, texto);
      cairo_move_to (cr, 558, (136 + (unidade_metr/20) * escalay));
      cairo_line_to (cr, 566, (136 + (unidade_metr/20) * escalay));
      cairo_set_font_size (cr, 11);
      strcpy (texto, "-0.05");
      cairo_move_to (cr, 570, (139 + (unidade_metr/20) * escalay));
      cairo_show_text (cr, texto);     
    }
  cairo_stroke (cr);
  
  return TRUE;
}

gboolean graf2_drawing (GtkWidget  *darea, cairo_t *cr, gpointer data)
{
  gchar    texto[128];
  GtkAllocation  alloc1;
  int i;

  gtk_widget_get_allocation (darea, &alloc1);

  //Eixo dos y
  cairo_set_line_width (cr, 2.);
  cairo_set_source_rgb (cr, 0., 0., 0.);
  cairo_move_to (cr, 22, 5);
  cairo_line_to (cr, 22, 270);
  cairo_move_to (cr, 28, 12);
  cairo_line_to (cr, 22, 5);
  cairo_line_to (cr, 16, 12);
  cairo_set_font_size (cr, 14);
  strcpy (texto, "v (m/s)");
  cairo_move_to (cr, 28, 25);
  cairo_show_text (cr, texto);
  cairo_stroke (cr);

  //Eixo dos x
  cairo_set_line_width (cr, 2.);
  cairo_set_source_rgb (cr, 0., 0., 0.);
  cairo_move_to (cr, 7, 136);
  cairo_line_to (cr, 650, 136);
  cairo_move_to (cr, 643, 142);
  cairo_line_to (cr, 650, 136);
  cairo_line_to (cr, 643, 130);
  cairo_set_font_size (cr, 14);
  strcpy (texto, "t (s)");
  cairo_move_to (cr, 635, 160);
  cairo_show_text (cr, texto);
  cairo_stroke (cr);

  //legenda
  gdouble r1 = 0.662, g1 = 0., b1 = 0.;
  
  cairo_set_line_width (cr, 3.);
  cairo_set_source_rgb (cr, r1, g1, b1);
  cairo_move_to (cr, 575, 10);
  cairo_line_to (cr, 600, 10);
  cairo_set_font_size (cr, 14);
  strcpy (texto, "Corpo 1");
  cairo_move_to (cr, 605, 15);
  cairo_show_text (cr, texto);
  cairo_stroke (cr);

  gdouble r2 = 0., g2 = 0.03, b2 = 0.392;
  cairo_set_line_width (cr, 3.);
  cairo_set_source_rgb (cr, r2, g2, b2);
  cairo_move_to (cr, 575, 22);
  cairo_line_to (cr, 600, 22);
  cairo_set_font_size (cr, 14);
  strcpy (texto, "Corpo 2");
  cairo_move_to (cr, 605, 28);
  cairo_show_text (cr, texto);
  cairo_stroke (cr);

  //tracejado de referência
  gint dy=5;
  cairo_set_line_width (cr, 1.);
  cairo_set_source_rgb (cr, 0., 0., 0.);
  for (i=0 ; i<22 ; ++i)
    {
      cairo_move_to (cr, 562, 30 + 2*i*dy);
      cairo_line_to (cr, 562, 30 + (2*i+1)*dy);
      cairo_stroke (cr);
    }

  gdouble escalay = gtk_range_get_value (GTK_RANGE (scale_2escalay));
  gdouble escalax = gtk_range_get_value (GTK_RANGE (scale_2escalax));
  int j = (int) ( ponto - (500/escalax));
  
  if(j < 0)
    {
      j = 0;
    }

  //Corpo 1 graf velo
  cairo_set_line_width (cr, 3.);
  cairo_set_source_rgb (cr, r1, g1, b1);
  cairo_move_to(cr, 22, 136 - velocidades_m1[j] * escalay);
        
  for (i=j ; i < ponto ; ++i)
    {
      cairo_line_to(cr, 22 + (i-j) * escalax * 1.08, 136 - velocidades_m1[i] * escalay);
    }  
  cairo_stroke(cr);
  
  if (i > (i-j))
    {
      cairo_set_line_width (cr, 5.);
      cairo_arc (cr, 562, 136 - velocidades_m1[i-1] * escalay, 3., 0, 2. * M_PI);
      cairo_stroke (cr);
    }

  //Corpo 2 graf velo
  cairo_set_line_width (cr, 3.);
  cairo_set_source_rgb (cr, r2, g2, b2);
  cairo_move_to(cr, 22, 136 - velocidades_m2[j] * escalay);
        
  for (i=j ; i < ponto ; ++i)
    {
      cairo_line_to(cr, 22 + (i-j) * escalax * 1.08, 136 - velocidades_m2[i] * escalay);
    }
  
  cairo_stroke(cr);

  if (i > (i-j))
    {
      cairo_set_line_width (cr, 5.);
      cairo_arc (cr, 562, 136 - velocidades_m2[i-1] * escalay, 3., 0, 2. * M_PI);
      cairo_stroke (cr);
    }
  
  //Valores eixo yy
  
  cairo_set_line_width (cr, 1.);
  cairo_set_source_rgb (cr, 0., 0., 0.);
  if ((136 - 2*unidade_veloc * escalay) > 30)
    {
      cairo_move_to (cr, 558, (136 - 2*unidade_veloc * escalay));
      cairo_line_to (cr, 566, (136 - 2*unidade_veloc * escalay));
      cairo_set_font_size (cr, 11);
      strcpy (texto, "2");
      cairo_move_to (cr, 570, (139 - 2*unidade_veloc * escalay));
      cairo_show_text (cr, texto);
    }
  if ((136 - unidade_veloc * escalay) > 30)
    {
      cairo_move_to (cr, 558, (136 - unidade_veloc * escalay));
      cairo_line_to (cr, 566, (136 - unidade_veloc * escalay));
      cairo_set_font_size (cr, 11);
      strcpy (texto, "1");
      cairo_move_to (cr, 570, (139 - unidade_veloc * escalay));
      cairo_show_text (cr, texto);
    }
  if ((136 - (unidade_veloc/2) * escalay) > 30 && escalay > 2.5)
    {
      cairo_move_to (cr, 558, (136 - (unidade_veloc/2) * escalay));
      cairo_line_to (cr, 566, (136 - (unidade_veloc/2) * escalay));
      cairo_set_font_size (cr, escalay > 2. ? 11 : 11 * escalay/2.);
      strcpy (texto, "0.5");
      cairo_move_to (cr, 570, (139 - (unidade_veloc/2) * escalay));
      cairo_show_text (cr, texto);
    }
  if ((136 - (unidade_veloc/4) * escalay) > 30 && escalay > 2.5)
    {
      cairo_move_to (cr, 558, (136 - (unidade_veloc/4) * escalay));
      cairo_line_to (cr, 566, (136 - (unidade_veloc/4) * escalay));
      cairo_set_font_size (cr, escalay > 2. ? 11 : 11 * escalay/2.);
      strcpy (texto, "0.25");
      cairo_move_to (cr, 570, (139 - (unidade_veloc/4) * escalay));
      cairo_show_text (cr, texto);
    }
   if ((136 - (unidade_veloc/4) * escalay) < 70)
    {
      cairo_move_to (cr, 558, (136 - (unidade_veloc/6.666) * escalay));
      cairo_line_to (cr, 566, (136 - (unidade_veloc/6.666) * escalay));
      cairo_set_font_size (cr, 11);
      strcpy (texto, "0.15");
      cairo_move_to (cr, 570, (139 - (unidade_veloc/6.666) * escalay));
      cairo_show_text (cr, texto);
      cairo_move_to (cr, 558, (136 - (unidade_veloc/20) * escalay));
      cairo_line_to (cr, 566, (136 - (unidade_veloc/20) * escalay));
      cairo_set_font_size (cr, 11);
      strcpy (texto, "0.05");
      cairo_move_to (cr, 570, (139 - (unidade_veloc/20) * escalay));
      cairo_show_text (cr, texto);     
    }
  cairo_stroke (cr);

   if ((136 + 2*unidade_veloc * escalay) < 245)
    {
      cairo_move_to (cr, 558, (136 + 2*unidade_veloc * escalay));
      cairo_line_to (cr, 566, (136 + 2*unidade_veloc * escalay));
      cairo_set_font_size (cr, 11);
      strcpy (texto, "-2");
      cairo_move_to (cr, 570, (139 + 2*unidade_veloc * escalay));
      cairo_show_text (cr, texto);
    }
  if ((136 + unidade_veloc * escalay) < 245)
    {
      cairo_move_to (cr, 558, (136 + unidade_veloc * escalay));
      cairo_line_to (cr, 566, (136 + unidade_veloc * escalay));
      cairo_set_font_size (cr, 11);
      strcpy (texto, "-1");
      cairo_move_to (cr, 570, (139 + unidade_veloc * escalay));
      cairo_show_text (cr, texto);
    }
  if ((136 + (unidade_veloc/2) * escalay) < 245 && escalay > 2.5)
    {
      cairo_move_to (cr, 558, (136 + (unidade_veloc/2) * escalay));
      cairo_line_to (cr, 566, (136 + (unidade_veloc/2) * escalay));
      cairo_set_font_size (cr, escalay > 2. ? 11 : 11 * escalay/2.);
      strcpy (texto, "-0.5");
      cairo_move_to (cr, 570, (139 + (unidade_veloc/2) * escalay));
      cairo_show_text (cr, texto);
    }
  if ((136 + (unidade_veloc/4) * escalay) < 245 && escalay > 2.5)
    {
      cairo_move_to (cr, 558, (136 + (unidade_veloc/4) * escalay));
      cairo_line_to (cr, 566, (136 + (unidade_veloc/4) * escalay));
      cairo_set_font_size (cr, escalay > 2. ? 11 : 11 * escalay/2.);
      strcpy (texto, "-0.25");
      cairo_move_to (cr, 570, (139 + (unidade_veloc/4) * escalay));
      cairo_show_text (cr, texto);
    }
   if ((136 + (unidade_veloc/4) * escalay) > 205)
    {
      cairo_move_to (cr, 558, (136 + (unidade_veloc/6.666) * escalay));
      cairo_line_to (cr, 566, (136 + (unidade_veloc/6.666) * escalay));
      cairo_set_font_size (cr, 11);
      strcpy (texto, "-0.15");
      cairo_move_to (cr, 570, (139 + (unidade_veloc/6.666) * escalay));
      cairo_show_text (cr, texto);
      cairo_move_to (cr, 558, (136 + (unidade_veloc/20) * escalay));
      cairo_line_to (cr, 566, (136 + (unidade_veloc/20) * escalay));
      cairo_set_font_size (cr, 11);
      strcpy (texto, "-0.05");
      cairo_move_to (cr, 570, (139 + (unidade_veloc/20) * escalay));
      cairo_show_text (cr, texto);
    }
  cairo_stroke (cr);
  return TRUE;
}

gboolean graf3_drawing (GtkWidget  *darea, cairo_t *cr, gpointer data)
{
  gchar    texto[128];
  GtkAllocation  alloc1;
  int i;

  gtk_widget_get_allocation (darea, &alloc1);

  
  if (gtk_combo_box_get_active(GTK_COMBO_BOX(combobox)) == 0 || gtk_combo_box_get_active(GTK_COMBO_BOX(combobox)) == 1)
    {
      //Eixo dos y
      cairo_set_line_width (cr, 2.);
      cairo_set_source_rgb (cr, 0., 0., 0.);
      cairo_move_to (cr, 22, 5);
      cairo_line_to (cr, 22, 270);
      cairo_move_to (cr, 28, 12);
      cairo_line_to (cr, 22, 5);
      cairo_line_to (cr, 16, 12);
      cairo_set_font_size (cr, 14);
      if(gtk_combo_box_get_active(GTK_COMBO_BOX(combobox)) == 0)
	strcpy (texto, "Ang. (rad)");
       if(gtk_combo_box_get_active(GTK_COMBO_BOX(combobox)) == 1)
	strcpy (texto, "Veloc. Ang. (rad/s)");
      cairo_move_to (cr, 28, 25);
      cairo_show_text (cr, texto);
      cairo_stroke (cr);

      //Eixo dos x
      cairo_set_line_width (cr, 2.);
      cairo_set_source_rgb (cr, 0., 0., 0.);
      cairo_move_to (cr, 7, 136);
      cairo_line_to (cr, 650, 136);
      cairo_move_to (cr, 643, 142);
      cairo_line_to (cr, 650, 136);
      cairo_line_to (cr, 643, 130);
      cairo_set_font_size (cr, 14);
      strcpy (texto, "t (s)");
      cairo_move_to (cr, 645, 160);
      cairo_show_text (cr, texto);
      cairo_stroke (cr);

      //tracejado de referência
      gint dy=5;
      cairo_set_line_width (cr, 1.);
      cairo_set_source_rgb (cr, 0., 0., 0.);
      for (i=0 ; i<22 ; ++i)
	{
	  cairo_move_to (cr, 604, 30 + 2*i*dy);
	  cairo_line_to (cr, 604, 30 + (2*i+1)*dy);
	  cairo_stroke (cr);
	}

      gdouble escalay = gtk_range_get_value (GTK_RANGE (scale_3escalay));
      gdouble escalax = gtk_range_get_value (GTK_RANGE (scale_3escalax));
      int j = (int) ( ponto - (500/escalax));
  
      if(j < 0)
	{
	  j = 0;
	}

      //Graf ângulo
      if (gtk_combo_box_get_active(GTK_COMBO_BOX(combobox)) == 0)
	{
	  cairo_set_line_width (cr, 3.);
	  cairo_set_source_rgb (cr, r3, g3, b3);
	  cairo_move_to(cr, 22, 136 - angulo_r[j] * escalay);
        
	  for (i=j ; i < ponto ; ++i)
	    {
	      cairo_line_to(cr, 22 + (i-j) * escalax * 1.17, 136 - angulo_r[i] * escalay);
	    }
  
	  cairo_stroke(cr);
	  
	  if (i > (i-j))
	    {
	      cairo_set_line_width (cr, 5.);
	      cairo_arc (cr, 604, 136 - angulo_r[i-1] * escalay, 3., 0, 2. * M_PI);
	      cairo_stroke (cr);
	    }

	  //Valores eixo yy
  
	  cairo_set_line_width (cr, 1.);
	  cairo_set_source_rgb (cr, 0., 0., 0.);
	  if ((136 - 2*unidade_ang * escalay) > 30)
	    {
	      cairo_move_to (cr, 600, (136 - 2*unidade_ang * escalay));
	      cairo_line_to (cr, 608, (136 - 2*unidade_ang * escalay));
	      cairo_set_font_size (cr, 11);
	      strcpy (texto, "2");
	      cairo_move_to (cr, 612, (139 - 2*unidade_ang * escalay));
	      cairo_show_text (cr, texto);
	    }
	  if ((136 - unidade_ang * escalay) > 30)
	    {
	      cairo_move_to (cr, 600, (136 - unidade_ang * escalay));
	      cairo_line_to (cr, 608, (136 - unidade_ang * escalay));
	      cairo_set_font_size (cr, 11);
	      strcpy (texto, "1");
	      cairo_move_to (cr, 612, (139 - unidade_ang * escalay));
	      cairo_show_text (cr, texto);
	    }
	  if ((136 - (unidade_ang/2) * escalay) > 30 && escalay > 2.)
	    {
	      cairo_move_to (cr, 600, (136 - (unidade_ang/2) * escalay));
	      cairo_line_to (cr, 608, (136 - (unidade_ang/2) * escalay));
	      cairo_set_font_size (cr, escalay > 1 ? 11 : 11 * escalay);
	      strcpy (texto, "0.5");
	      cairo_move_to (cr, 612, (139 - (unidade_ang/2) * escalay));
	      cairo_show_text (cr, texto);
	    }
	  if ((136 - (unidade_ang/4) * escalay) > 30 && escalay > 2.)
	    {
	      cairo_move_to (cr, 600, (136 - (unidade_ang/4) * escalay));
	      cairo_line_to (cr, 608, (136 - (unidade_ang/4) * escalay));
	      cairo_set_font_size (cr, escalay > 1 ? 11 : 11 * escalay);
	      strcpy (texto, "0.25");
	      cairo_move_to (cr, 612, (139 - (unidade_ang/4) * escalay));
	      cairo_show_text (cr, texto);
	    }
	  if ((136 - (unidade_ang/4) * escalay) < 70)
	    {
	      cairo_move_to (cr, 600, (136 - (unidade_ang/6.666) * escalay));
	      cairo_line_to (cr, 608, (136 - (unidade_ang/6.666) * escalay));
	      cairo_set_font_size (cr, 11);
	      strcpy (texto, "0.15");
	      cairo_move_to (cr, 612, (139 - (unidade_ang/6.666) * escalay));
	      cairo_show_text (cr, texto);
	      cairo_move_to (cr, 600, (136 - (unidade_ang/20) * escalay));
	      cairo_line_to (cr, 608, (136 - (unidade_ang/20) * escalay));
	      cairo_set_font_size (cr, 11);
	      strcpy (texto, "0.05");
	      cairo_move_to (cr, 612, (139 - (unidade_ang/20) * escalay));
	      cairo_show_text (cr, texto);     
	    }
	  cairo_stroke (cr);

	  if ((136 + 2*unidade_ang * escalay) < 245)
	    {
	      cairo_move_to (cr, 600, (136 + 2*unidade_ang * escalay));
	      cairo_line_to (cr, 608, (136 + 2*unidade_ang * escalay));
	      cairo_set_font_size (cr, 11);
	      strcpy (texto, "-2");
	      cairo_move_to (cr, 612, (139 + 2*unidade_ang * escalay));
	      cairo_show_text (cr, texto);
	    }
	  if ((136 + unidade_ang * escalay) < 245)
	    {
	      cairo_move_to (cr, 600, (136 + unidade_ang * escalay));
	      cairo_line_to (cr, 608, (136 + unidade_ang * escalay));
	      cairo_set_font_size (cr, 11);
	      strcpy (texto, "-1");
	      cairo_move_to (cr, 612, (139 + unidade_ang * escalay));
	      cairo_show_text (cr, texto);
	    }
	  if ((136 + (unidade_ang/2) * escalay) < 245 && escalay > 2.)
	    {
	      cairo_move_to (cr, 600, (136 + (unidade_ang/2) * escalay));
	      cairo_line_to (cr, 608, (136 + (unidade_ang/2) * escalay));
	      cairo_set_font_size (cr, escalay > 1 ? 11 : 11 * escalay);
	      strcpy (texto, "-0.5");
	      cairo_move_to (cr, 612, (139 + (unidade_ang/2) * escalay));
	      cairo_show_text (cr, texto);
	    }
	  if ((136 + (unidade_ang/4) * escalay) < 245 && escalay > 2.)
	    {
	      cairo_move_to (cr, 600, (136 + (unidade_ang/4) * escalay));
	      cairo_line_to (cr, 608, (136 + (unidade_ang/4) * escalay));
	      cairo_set_font_size (cr, escalay > 1 ? 11 : 11 * escalay);
	      strcpy (texto, "-0.25");
	      cairo_move_to (cr, 612, (139 + (unidade_ang/4) * escalay));
	      cairo_show_text (cr, texto);
	    }
	  if ((136 + (unidade_ang/4) * escalay) > 202)
	    {
	      cairo_move_to (cr, 600, (136 + (unidade_ang/6.666) * escalay));
	      cairo_line_to (cr, 608, (136 + (unidade_ang/6.666) * escalay));
	      cairo_set_font_size (cr, 11);
	      strcpy (texto, "-0.15");
	      cairo_move_to (cr, 612, (139 + (unidade_ang/6.666) * escalay));
	      cairo_show_text (cr, texto);
	      cairo_move_to (cr, 600, (136 + (unidade_ang/20) * escalay));
	      cairo_line_to (cr, 608, (136 + (unidade_ang/20) * escalay));
	      cairo_set_font_size (cr, 11);
	      strcpy (texto, "-0.05");
	      cairo_move_to (cr, 612, (139 + (unidade_ang/20) * escalay));
	      cairo_show_text (cr, texto);     
	    }
	  cairo_stroke (cr);
	}

      //Graf veloc angular
      if (gtk_combo_box_get_active(GTK_COMBO_BOX(combobox)) == 1)
	{
	  cairo_set_line_width (cr, 3.);
	  cairo_set_source_rgb (cr, r3, g3, b3);
	  cairo_move_to(cr, 22, 136 - velocidade_angular_r[j] * escalay);
        
	  for (i=j ; i < ponto ; ++i)
	    {
	      cairo_line_to(cr, 22 + (i-j) * escalax * 1.17, 136 - velocidade_angular_r[i] * escalay);
	    }
  
	  cairo_stroke(cr);

	  if (i > (i-j))
	    {
	      cairo_set_line_width (cr, 5.);
	      cairo_arc (cr, 604, 136 - velocidade_angular_r[i-1] * escalay, 3., 0, 2. * M_PI);
	      cairo_stroke (cr);
	    }

	  //Valores eixo yy
  
	  cairo_set_line_width (cr, 1.);
	  cairo_set_source_rgb (cr, 0., 0., 0.);
	  if ((136 - 10*unidade_v_ang * escalay) > 30)
	    {
	      cairo_move_to (cr, 600, (136 - 10*unidade_v_ang * escalay));
	      cairo_line_to (cr, 608, (136 - 10*unidade_v_ang * escalay));
	      cairo_set_font_size (cr, 11);
	      strcpy (texto, "10");
	      cairo_move_to (cr, 612, (139 - 10*unidade_v_ang * escalay));
	      cairo_show_text (cr, texto);
	    }
	  if ((136 - 5*unidade_v_ang * escalay) > 30)
	    {
	      cairo_move_to (cr, 600, (136 - 5*unidade_v_ang * escalay));
	      cairo_line_to (cr, 608, (136 - 5*unidade_v_ang * escalay));
	      cairo_set_font_size (cr, 11);
	      strcpy (texto, "5");
	      cairo_move_to (cr, 612, (139 - 5*unidade_v_ang * escalay));
	      cairo_show_text (cr, texto);
	    }
	  if ((136 - 3*unidade_v_ang * escalay) > 30)
	    {
	      cairo_move_to (cr, 600, (136 - 3*unidade_v_ang * escalay));
	      cairo_line_to (cr, 608, (136 - 3*unidade_v_ang * escalay));
	      cairo_set_font_size (cr, 11);
	      strcpy (texto, "3");
	      cairo_move_to (cr, 612, (139 - 3*unidade_v_ang * escalay));
	      cairo_show_text (cr, texto);
	    }
	  if ((136 - 2*unidade_v_ang * escalay) > 30 && escalay > 2.)
	    {
	      cairo_move_to (cr, 600, (136 - 2*unidade_v_ang * escalay));
	      cairo_line_to (cr, 608, (136 - 2*unidade_v_ang * escalay));
	      cairo_set_font_size (cr, 11);
	      strcpy (texto, "2");
	      cairo_move_to (cr, 612, (139 - 2*unidade_v_ang * escalay));
	      cairo_show_text (cr, texto);
	    }
	  if ((136 - unidade_v_ang * escalay) > 30 && escalay > 2.)
	    {
	      cairo_move_to (cr, 600, (136 - unidade_v_ang * escalay));
	      cairo_line_to (cr, 608, (136 - unidade_v_ang * escalay));
	      cairo_set_font_size (cr, 11);
	      strcpy (texto, "1");
	      cairo_move_to (cr, 612, (139 - unidade_v_ang * escalay));
	      cairo_show_text (cr, texto);
	    }
	  if ((136 - (unidade_v_ang/2) * escalay) > 30 && escalay > 4.5)
	    {
	      cairo_move_to (cr, 600, (136 - (unidade_v_ang/2) * escalay));
	      cairo_line_to (cr, 608, (136 - (unidade_v_ang/2) * escalay));
	      cairo_set_font_size (cr, escalay > 1 ? 11 : 11 * escalay);
	      strcpy (texto, "0.5");
	      cairo_move_to (cr, 612, (139 - (unidade_v_ang/2) * escalay));
	      cairo_show_text (cr, texto);
	    }
	  if ((136 - (unidade_v_ang/4) * escalay) > 30 && escalay > 4.5)
	    {
	      cairo_move_to (cr, 600, (136 - (unidade_v_ang/4) * escalay));
	      cairo_line_to (cr, 608, (136 - (unidade_v_ang/4) * escalay));
	      cairo_set_font_size (cr, escalay > 1 ? 11 : 11 * escalay);
	      strcpy (texto, "0.25");
	      cairo_move_to (cr, 612, (139 - (unidade_v_ang/4) * escalay));
	      cairo_show_text (cr, texto);
	    }
	  if ((136 - (unidade_v_ang/4) * escalay) < 70)
	    {
	      cairo_move_to (cr, 600, (136 - (unidade_v_ang/6.666) * escalay));
	      cairo_line_to (cr, 608, (136 - (unidade_v_ang/6.666) * escalay));
	      cairo_set_font_size (cr, 11);
	      strcpy (texto, "0.15");
	      cairo_move_to (cr, 612, (139 - (unidade_v_ang/6.666) * escalay));
	      cairo_show_text (cr, texto);
	      cairo_move_to (cr, 600, (136 - (unidade_v_ang/20) * escalay));
	      cairo_line_to (cr, 608, (136 - (unidade_v_ang/20) * escalay));
	      cairo_set_font_size (cr, 11);
	      strcpy (texto, "0.05");
	      cairo_move_to (cr, 612, (139 - (unidade_v_ang/20) * escalay));
	      cairo_show_text (cr, texto);     
	    }
	  cairo_stroke (cr);

	  if ((136 + 10*unidade_v_ang * escalay) < 245)
	    {
	      cairo_move_to (cr, 600, (136 + 10*unidade_v_ang * escalay));
	      cairo_line_to (cr, 608, (136 + 10*unidade_v_ang * escalay));
	      cairo_set_font_size (cr, 11);
	      strcpy (texto, "-10");
	      cairo_move_to (cr, 612, (139 + 10*unidade_v_ang * escalay));
	      cairo_show_text (cr, texto);
	    }
	  if ((136 + 5*unidade_v_ang * escalay) < 245)
	    {
	      cairo_move_to (cr, 600, (136 + 5*unidade_v_ang * escalay));
	      cairo_line_to (cr, 608, (136 + 5*unidade_v_ang * escalay));
	      cairo_set_font_size (cr, 11);
	      strcpy (texto, "-5");
	      cairo_move_to (cr, 612, (139 + 5*unidade_v_ang * escalay));
	      cairo_show_text (cr, texto);
	    }
	  if ((136 + 3*unidade_v_ang * escalay) < 245)
	    {
	      cairo_move_to (cr, 600, (136 + 3*unidade_v_ang * escalay));
	      cairo_line_to (cr, 608, (136 + 3*unidade_v_ang * escalay));
	      cairo_set_font_size (cr, 11);
	      strcpy (texto, "-3");
	      cairo_move_to (cr, 612, (139 + 3*unidade_v_ang * escalay));
	      cairo_show_text (cr, texto);
	    }
	  if ((136 + 2*unidade_v_ang * escalay) < 245 && escalay > 2.)
	    {
	      cairo_move_to (cr, 600, (136 + 2*unidade_v_ang * escalay));
	      cairo_line_to (cr, 608, (136 + 2*unidade_v_ang * escalay));
	      cairo_set_font_size (cr, 11);
	      strcpy (texto, "-2");
	      cairo_move_to (cr, 612, (139 + 2*unidade_v_ang * escalay));
	      cairo_show_text (cr, texto);
	    }
	  if ((136 + unidade_v_ang * escalay) < 245 && escalay > 2.)
	    {
	      cairo_move_to (cr, 600, (136 + unidade_v_ang * escalay));
	      cairo_line_to (cr, 608, (136 + unidade_v_ang * escalay));
	      cairo_set_font_size (cr, 11);
	      strcpy (texto, "-1");
	      cairo_move_to (cr, 612, (139 + unidade_v_ang * escalay));
	      cairo_show_text (cr, texto);
	    }
	  if ((136 + (unidade_v_ang/2) * escalay) < 245 && escalay > 4.5)
	    {
	      cairo_move_to (cr, 600, (136 + (unidade_v_ang/2) * escalay));
	      cairo_line_to (cr, 608, (136 + (unidade_v_ang/2) * escalay));
	      cairo_set_font_size (cr, escalay > 1 ? 11 : 11 * escalay);
	      strcpy (texto, "-0.5");
	      cairo_move_to (cr, 612, (139 + (unidade_v_ang/2) * escalay));
	      cairo_show_text (cr, texto);
	    }
	  if ((136 + (unidade_v_ang/4) * escalay) < 245 && escalay > 4.5)
	    {
	      cairo_move_to (cr, 600, (136 + (unidade_v_ang/4) * escalay));
	      cairo_line_to (cr, 608, (136 + (unidade_v_ang/4) * escalay));
	      cairo_set_font_size (cr, escalay > 1 ? 11 : 11 * escalay);
	      strcpy (texto, "-0.25");
	      cairo_move_to (cr, 612, (139 + (unidade_v_ang/4) * escalay));
	      cairo_show_text (cr, texto);
	    }
	  if ((136 + (unidade_v_ang/4) * escalay) > 202)
	    {
	      cairo_move_to (cr, 600, (136 + (unidade_v_ang/6.666) * escalay));
	      cairo_line_to (cr, 608, (136 + (unidade_v_ang/6.666) * escalay));
	      cairo_set_font_size (cr, 11);
	      strcpy (texto, "-0.15");
	      cairo_move_to (cr, 612, (139 + (unidade_v_ang/6.666) * escalay));
	      cairo_show_text (cr, texto);
	      cairo_move_to (cr, 600, (136 + (unidade_v_ang/20) * escalay));
	      cairo_line_to (cr, 608, (136 + (unidade_v_ang/20) * escalay));
	      cairo_set_font_size (cr, 11);
	      strcpy (texto, "-0.05");
	      cairo_move_to (cr, 612, (139 + (unidade_v_ang/20) * escalay));
	      cairo_show_text (cr, texto);     
	    }
	  cairo_stroke (cr);
	}
    }
  else if (gtk_combo_box_get_active(GTK_COMBO_BOX(combobox)) == 2)
    {
      //Eixo dos y
      cairo_set_line_width (cr, 2.);
      cairo_set_source_rgb (cr, 0., 0., 0.);
      cairo_move_to (cr, 330, 5);
      cairo_line_to (cr, 330, 270);
      cairo_move_to (cr, 336, 12);
      cairo_line_to (cr, 330, 5);
      cairo_line_to (cr, 324, 12);
      cairo_set_font_size (cr, 14);
      strcpy (texto, "Veloc. Ang. (rad/s)");
      cairo_move_to (cr, 192, 20);
      cairo_show_text (cr, texto);
      cairo_stroke (cr);

      //Eixo dos x
      cairo_set_line_width (cr, 2.);
      cairo_set_source_rgb (cr, 0., 0., 0.);
      cairo_move_to (cr, 10, 136);
      cairo_line_to (cr, 650, 136);
      cairo_move_to (cr, 643, 142);
      cairo_line_to (cr, 650, 136);
      cairo_line_to (cr, 643, 130);
      cairo_set_font_size (cr, 14);
      strcpy (texto, "Ang. (rad)");
      cairo_move_to (cr, 605, 160);
      cairo_show_text (cr, texto);
      cairo_stroke (cr);

  
      gdouble r3 = 0.7137, g3 = 0.357, b3 = 0.; 
  
      gdouble escalay = gtk_range_get_value (GTK_RANGE (scale_3escalay));
      gdouble escalax = gtk_range_get_value (GTK_RANGE (scale_3escalax));

      //Graf veloc angular em função do ângulo
      cairo_set_line_width (cr, 3.);
      cairo_set_source_rgb (cr, r3, g3, b3);
      cairo_move_to(cr, 330 + angulo_r[h] * escalax, 136 - velocidade_angular_r[h] * escalay);
        
      for (i=h ; i < ponto ; ++i)
	{
	  cairo_line_to(cr, 330 + angulo_r[i] * escalax, 136 - velocidade_angular_r[i] * escalay);
	}

      if (i > 50 && i < 600)
	{
	  ++h;
	}
  
      cairo_stroke(cr);

      cairo_set_line_width (cr, 5.);
      cairo_arc (cr, 330 + angulo_r[i-1] * escalax, 136 - velocidade_angular_r[i-1] * escalay, 3., 0, 2. * M_PI);
      cairo_stroke (cr);
      
      //Ponto presente
      cairo_set_line_width (cr, 2.);
      cairo_set_source_rgb (cr, 0., 0., 0.);
      cairo_set_font_size (cr, 14);
      sprintf (texto, "(%.2lf ; %.2lf)", teta, v_ang);
      cairo_move_to (cr, 565, 40);
      cairo_show_text (cr, texto);
      cairo_stroke (cr);
    }
  return TRUE;
}
