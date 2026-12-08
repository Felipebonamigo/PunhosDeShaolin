// Gera as tabelas de Data/ a partir do protótipo web (web/js/motor.js).
//
// O protótipo mede em pixels de uma tela 960×540; a versão Unreal mede em centímetros.
// Um lutador do protótipo tem 72 px de altura e um monge de verdade ~180 cm, então
// 1 px = 2,5 cm. Distâncias, velocidades e a gravidade usam esse fator; tempos (s),
// dano e chi ficam iguais. Os alcances são ponto de partida: na versão 3D o acerto sai
// do golpe animado, e a tabela serve à IA ("perto o bastante para atacar") e ao ajuste.
//
// APOSENTADO em 08/12/2026: o jogo 3D divergiu do protótipo (chefes em etapas, poderes, inimigos novos) e as
// tabelas de Data/ passaram a ser a fonte. Rodar isto apagaria o que foi feito nelas; fica só como registro de como
// os números saíram do protótipo. Para rodar mesmo assim (comparar): node Tools/exportar-dados-do-prototipo.js --forcar
'use strict';
if (!process.argv.includes('--forcar')) {
    console.error('Aposentado em 08/12/2026: Data/ é a fonte. Use --forcar só para comparar (e não faça commit do resultado).');
    process.exit(1);
}
const fs = require('fs');
const path = require('path');
const Motor = require('../web/js/motor.js');

const CM_POR_PX = 2.5;
const raiz = path.join(__dirname, '..');
const cm = v => (v == null ? 0 : Math.round(v * CM_POR_PX));
const num = v => (v == null ? 0 : v);
const bool = v => (v ? 'True' : 'False');
const texto = v => {
    const s = v == null ? '' : String(v);
    return /[",\n]/.test(s) ? `"${s.replace(/"/g, '""')}"` : s;
};
const escrever = (arquivo, cabecalho, linhas) => {
    const conteudo = [cabecalho.join(','), ...linhas.map(l => l.map(texto).join(','))].join('\n') + '\n';
    fs.writeFileSync(path.join(raiz, 'Data', arquivo), conteudo);
    console.log(`Data/${arquivo}: ${linhas.length} linhas`);
};

// ── Golpes ─────────────────────────────────────────────────────────────────────────────
// IaPeso: chance relativa de a IA escolher o golpe quando está perto (0 = a IA não usa de perto).
// A primeira coluna, Name, é a chave da linha no DataTable do Unreal: "<lutador>.<golpe>".
const cabecalhoGolpes = ['Name', 'Lutador', 'Golpe', 'Nome', 'Tipo', 'Projetil', 'Dano', 'Chi', 'Inicio', 'Ativo', 'Total',
    'Alcance', 'Altura', 'Recuo', 'Lanca', 'Avanco', 'Velocidade', 'Repete', 'Congela', 'Tremor',
    'Derruba', 'DerrubaNoFim', 'DosDoisLados', 'Proximo', 'Texto', 'Som', 'IaPeso'];
const golpes = [];
const todos = Object.assign({}, Motor.PERSONAGENS, Motor.INIMIGOS);
for (const [idLutador, def] of Object.entries(todos)) {
    for (const [idGolpe, g] of Object.entries(def.golpes)) {
        golpes.push([`${idLutador}.${idGolpe}`, idLutador, idGolpe, g.nome || '', g.tipo || 'normal', g.projetil || '',
            num(g.dano), num(g.chi), num(g.inicio), num(g.ativo), num(g.total),
            cm(g.alcance), cm(g.altura), cm(g.recuo), cm(g.lanca), cm(g.avanco), cm(g.velocidade), num(g.repete),
            num(g.congela), num(g.tremor), bool(g.derruba), bool(g.derrubaNoFim), bool(g.dosDoisLados),
            g.proximo ? `${idLutador}.${g.proximo}` : '', g.texto || '', g.som || '',
            num(def.ia && def.ia.pesos ? def.ia.pesos[idGolpe] : 0)]);
    }
}
escrever('Golpes.csv', cabecalhoGolpes, golpes);

// ── Lutadores ──────────────────────────────────────────────────────────────────────────
const cabecalhoLutadores = ['Name', 'Nome', 'Titulo', 'Lado', 'Vida', 'Velocidade', 'Corrida', 'Escala', 'Pontos',
    'Chefe', 'Armadura', 'Teleporta', 'Invoca', 'Arma',
    'IaAlcance', 'IaAgressividade', 'IaDefende', 'IaPausaMin', 'IaPausaMax', 'IaInveste', 'IaArremessa', 'IaDistanciaMin', 'IaDistanciaMax'];
const lutadores = [];
for (const [id, def] of Object.entries(todos)) {
    const ia = def.ia || {};
    const jogador = !!Motor.PERSONAGENS[id];
    lutadores.push([id, def.nome, def.titulo || '', jogador ? 'jogador' : 'inimigo', def.vida, cm(def.velocidade), cm(def.corrida),
        num(def.escala || 1), num(def.pontos), bool(def.chefe), bool(def.armadura), num(def.teleporta), bool(def.invoca), def.arma || '',
        cm(ia.alcance), num(ia.agressividade), num(ia.defende), ia.pausa ? ia.pausa[0] : 0, ia.pausa ? ia.pausa[1] : 0,
        num(ia.investe), num(ia.arremessa), ia.distancia ? cm(ia.distancia[0]) : 0, ia.distancia ? cm(ia.distancia[1]) : 0]);
}
escrever('Lutadores.csv', cabecalhoLutadores, lutadores);

// ── Ondas das fases ────────────────────────────────────────────────────────────────────
// No protótipo a onda dispara quando o jogador passa de x; aqui vira a distância percorrida
// desde o início da fase, em cm. Na versão 3D cada onda terá um volume de gatilho no mapa.
const cabecalhoOndas = ['Name', 'Fase', 'NomeDaFase', 'Ordem', 'Distancia', 'Inimigos', 'Chefe'];
const ondas = [];
for (const fase of Motor.FASES) {
    fase.ondas.forEach((onda, i) => {
        const lista = onda.inimigos.map(([tipo, qtd]) => `${tipo}x${qtd}`).join(' ');
        ondas.push([`fase${fase.numero}.onda${i + 1}`, fase.numero, fase.nome, i + 1, cm(onda.x), lista, onda.chefe || '']);
    });
}
escrever('Ondas.csv', cabecalhoOndas, ondas);

// ── Fases ──────────────────────────────────────────────────────────────────────────────
// Comprimento: do início da fase até onde o jogador termina, em cm (no mapa, ao longo do eixo do diretor da fase).
// Mapa: o nível da Unreal que o menu abre para a fase.
const MAPAS = { 0: 'L_Treino', 1: 'L_Fase1_Patio', 2: 'L_Fase2_Floresta', 3: 'L_Fase3_Poco', 4: 'L_Fase4_Torre' };
const cabecalhoFases = ['Name', 'Numero', 'Nome', 'Cenario', 'Comprimento', 'Mapa'];
escrever('Fases.csv', cabecalhoFases, Motor.FASES.map(f => [`fase${f.numero}`, f.numero, f.nome, f.cenario, cm(f.comprimento), MAPAS[f.numero] || '']));
