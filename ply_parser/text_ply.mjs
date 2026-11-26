import PlyParserModule from './ply_parser.js'
import { readFileSync } from 'fs'

const instance = await PlyParserModule()
const parser = new instance.PlyParser()

const contentA = readFileSync('./assets/alexplatz.ply', 'utf8')
parser.parse_mesh_a(contentA)

console.log(`Mesh A: ${parser.count_a()} puntos`)

const verts = new Float32Array(parser.get_vertices_a())
console.log(`Primeros 3 puntos:`)
console.log(`  P1: ${verts[0].toFixed(2)}, ${verts[1].toFixed(2)}, ${verts[2].toFixed(2)}`)
console.log(`  P2: ${verts[3].toFixed(2)}, ${verts[4].toFixed(2)}, ${verts[5].toFixed(2)}`)
console.log(`  P3: ${verts[6].toFixed(2)}, ${verts[7].toFixed(2)}, ${verts[8].toFixed(2)}`)

parser.delete()