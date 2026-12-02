// Calculadora visual em Rust (egui/eframe).
// Executar: cargo run --release
// Teclado: números, + - * / ^ .  Enter (=)  Backspace (apagar)  Esc (limpar)  r (raiz)

// Não abre a janela de console junto com a calculadora (no modo release).
#![cfg_attr(not(debug_assertions), windows_subsystem = "windows")]

use eframe::egui;

// Cada caractere é uma tecla; ROTULOS tem o texto mostrado no botão correspondente.
const TECLAS: &str = "C<r^789/456*123-0.=+";
const ROTULOS: [&str; 20] = [
    "C", "←", "√", "^", //
    "7", "8", "9", "÷", //
    "4", "5", "6", "×", //
    "1", "2", "3", "−", //
    "0", ".", "=", "+",
];
const MAX_DIGITOS: usize = 15;

fn calcular(a: f64, op: char, b: f64) -> Result<f64, String> {
    match op {
        '+' => Ok(a + b),
        '-' => Ok(a - b),
        '*' => Ok(a * b),
        '/' if b == 0.0 => Err("Divisão por zero".into()),
        '/' => Ok(a / b),
        '^' => Ok(a.powf(b)),
        _ => Err("Operador inválido".into()),
    }
}

fn formatar(r: f64) -> Result<String, String> {
    if !r.is_finite() {
        return Err("Resultado inválido".into());
    }
    if r == r.trunc() && r.abs() < 1e15 {
        return Ok(format!("{}", r as i64));
    }
    // 12 algarismos significativos, sem zeros sobrando no fim
    let texto = format!("{:.*e}", 11, r);
    let valor: f64 = texto.parse().unwrap_or(r);
    Ok(if valor.abs() >= 1e15 || valor.abs() < 1e-6 {
        format!("{valor:e}")
    } else {
        format!("{valor}")
    })
}

fn tecla_do_caractere(ch: char) -> Option<char> {
    match ch {
        '0'..='9' | '+' | '-' | '*' | '/' | '^' | '.' | '=' => Some(ch),
        ',' => Some('.'),
        'c' | 'C' => Some('C'),
        'r' | 'R' => Some('r'),
        _ => None,
    }
}

/// Estado e regras da calculadora, sem nada de interface.
struct Calculadora {
    visor: String,
    acumulado: f64,
    operador: Option<char>,
    substituir: bool, // o próximo dígito substitui o visor
    pronto: bool,     // o visor contém um segundo operando digitado
    erro: bool,
}

impl Default for Calculadora {
    fn default() -> Self {
        Self {
            visor: "0".into(),
            acumulado: 0.0,
            operador: None,
            substituir: true,
            pronto: false,
            erro: false,
        }
    }
}

impl Calculadora {
    fn numero(&self) -> f64 {
        self.visor.parse().unwrap_or(0.0)
    }

    fn pressionar(&mut self, tecla: char) {
        if tecla == 'C' {
            *self = Self::default();
            return;
        }
        let eh_digito = tecla.is_ascii_digit() || tecla == '.';
        if self.erro {
            if !eh_digito {
                return;
            }
            *self = Self::default();
        }
        let resultado = match tecla {
            _ if eh_digito => {
                self.digito(tecla);
                Ok(())
            }
            '<' => {
                self.apagar();
                Ok(())
            }
            'r' => self.raiz(),
            '=' => self.igual(),
            op => self.operacao(op),
        };
        if let Err(mensagem) = resultado {
            self.visor = mensagem;
            self.erro = true;
        }
    }

    fn digito(&mut self, d: char) {
        if self.substituir {
            self.visor = if d == '.' { "0.".into() } else { d.to_string() };
            self.substituir = false;
        } else if d == '.' {
            if !self.visor.contains('.') {
                self.visor.push('.');
            }
        } else if self.visor == "0" {
            self.visor = d.to_string();
        } else if self.visor.len() < MAX_DIGITOS {
            self.visor.push(d);
        }
        self.pronto = true;
    }

    fn apagar(&mut self) {
        if self.substituir {
            return;
        }
        self.visor.pop();
        if self.visor.is_empty() || self.visor == "-" {
            self.visor = "0".into();
        }
    }

    fn mostrar(&mut self, r: f64) -> Result<(), String> {
        self.visor = formatar(r)?;
        self.substituir = true;
        Ok(())
    }

    fn raiz(&mut self) -> Result<(), String> {
        let v = self.numero();
        if v < 0.0 {
            return Err("Raiz de negativo".into());
        }
        self.pronto = true;
        self.mostrar(v.sqrt())
    }

    fn operacao(&mut self, op: char) -> Result<(), String> {
        match self.operador {
            Some(atual) if self.pronto => {
                let r = calcular(self.acumulado, atual, self.numero())?;
                self.mostrar(r)?;
                self.acumulado = r;
            }
            None => self.acumulado = self.numero(),
            Some(_) => {} // só troca o operador
        }
        self.operador = Some(op);
        self.substituir = true;
        self.pronto = false;
        Ok(())
    }

    fn igual(&mut self) -> Result<(), String> {
        let Some(atual) = self.operador.take() else {
            return Ok(());
        };
        self.pronto = false;
        let r = calcular(self.acumulado, atual, self.numero())?;
        self.mostrar(r)
    }
}

#[derive(Default)]
struct App {
    calc: Calculadora,
}

impl eframe::App for App {
    fn ui(&mut self, ui: &mut egui::Ui, _frame: &mut eframe::Frame) {
        // Teclado físico
        let teclas: Vec<char> = ui.input(|entrada| {
            entrada
                .events
                .iter()
                .filter_map(|evento| match evento {
                    egui::Event::Text(texto) => texto.chars().next().and_then(tecla_do_caractere),
                    egui::Event::Key { key, pressed: true, .. } => match key {
                        egui::Key::Enter => Some('='),
                        egui::Key::Backspace => Some('<'),
                        egui::Key::Escape => Some('C'),
                        _ => None,
                    },
                    _ => None,
                })
                .collect()
        });
        for tecla in teclas {
            self.calc.pressionar(tecla);
        }

        egui::Frame::central_panel(ui.style()).show(ui, |ui| {
            // Visor
            let largura = ui.available_width();
            ui.allocate_ui_with_layout(
                egui::vec2(largura, 70.0),
                egui::Layout::right_to_left(egui::Align::Center),
                |ui| {
                    ui.add_space(6.0);
                    ui.label(egui::RichText::new(&self.calc.visor).size(34.0).strong());
                },
            );

            // Botões
            let espaco = ui.spacing().item_spacing;
            let tamanho = egui::vec2((largura - 3.0 * espaco.x) / 4.0, 58.0);
            for linha in 0..5 {
                ui.horizontal(|ui| {
                    for coluna in 0..4 {
                        let i = linha * 4 + coluna;
                        let tecla = TECLAS.as_bytes()[i] as char;
                        let mut botao = egui::Button::new(egui::RichText::new(ROTULOS[i]).size(22.0));
                        if tecla == '=' {
                            botao = botao.fill(egui::Color32::from_rgb(0xce, 0x42, 0x2b));
                        }
                        if ui.add_sized(tamanho, botao).clicked() {
                            self.calc.pressionar(tecla);
                        }
                    }
                });
            }
        });
    }
}

fn main() -> eframe::Result {
    let opcoes = eframe::NativeOptions {
        viewport: egui::ViewportBuilder::default()
            .with_title("Calculadora Rust")
            .with_inner_size([320.0, 392.0])
            .with_resizable(false)
            .with_maximize_button(false),
        ..Default::default()
    };
    eframe::run_native("Calculadora Rust", opcoes, Box::new(|_| Ok(Box::new(App::default()))))
}
