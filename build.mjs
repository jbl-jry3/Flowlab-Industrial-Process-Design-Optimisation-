import { readFileSync, writeFileSync, mkdirSync } from 'node:fs';
import { fileURLToPath } from 'node:url';
import { dirname, join } from 'node:path';

const base = dirname(fileURLToPath(import.meta.url));
const read = name => readFileSync(join(base, name), 'utf8');
const runs = JSON.parse(read('duties.json').replace(/^\uFEFF/, ''));
const fields = ['flow','requiredHead','pumpHead','speed','valvePower','speedPower'];
if (runs.length !== 4 || runs.some((row, i) =>
  row.flow !== 10 * i || fields.some(key => !Number.isFinite(row[key]) || row[key] < 0)
)) throw Error('Expected four valid C++ operating points.');
const markup = read('app.html').replace('/* DUTY_TABLE */ null', JSON.stringify(runs));
mkdirSync(join(base, 'public'), { recursive: true });
writeFileSync(join(base, 'public', 'index.html'), markup, 'utf8');
console.log('Built standalone public/index.html');
