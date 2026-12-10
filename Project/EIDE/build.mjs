/* Uses EIDE's real unify_builder and model; does NOT invoke CMake. */
import fs from 'node:fs';
import path from 'node:path';
import os from 'node:os';
import {createRequire} from 'node:module';
import {spawnSync} from 'node:child_process';
import {fileURLToPath} from 'node:url';
const root=path.resolve(path.dirname(fileURLToPath(import.meta.url)),'../..');
const extension=process.env.EIDE_EXTENSION_DIR ||
  fs.readdirSync(path.join(os.homedir(),'.vscode/extensions')).filter(n=>n.startsWith('cl.eide-')).sort().reverse().map(n=>path.join(os.homedir(),'.vscode/extensions',n))[0];
if(!extension) throw Error('EIDE extension not found; set EIDE_EXTENSION_DIR.');
const require=createRequire(path.join(extension,'package.json'));
const YAML=require('yaml');
const configFile=process.env.FW_EIDE_CONFIG||path.join(root,'.eide/eide.yml');
const cfg=YAML.parse(fs.readFileSync(configFile,'utf8'));
const targetName=process.argv[2]||'F103ZE_GCC_Debug';
const target=cfg.targets[targetName];
if(!target) throw Error('Unknown target '+targetName);
const compiler=target.toolchain;
const tc=target.toolchainConfigMap[compiler];
const toolRoot=compiler==='GCC'?(process.env.ARM_GCC_ROOT||path.join(os.homedir(),'.eide/tools/gcc_arm')):process.env.AC5_ROOT;
const sourceList=[];
function visit(folder,prefix) {
  const virtual=prefix?prefix+'/'+folder.name:folder.name;
  if(target.excludeList.includes(virtual)) return;
  for(const file of folder.files||[]) {
    if(/\.(c|cc|cpp|cxx|s|asm)$/i.test(file.path) &&
       !target.excludeList.includes(virtual+'/'+path.basename(file.path))) sourceList.push(file.path);
  }
  for(const sub of folder.folders||[]) visit(sub,virtual);
}
visit(cfg.virtualFolder,'');
if(process.argv.includes('--list-sources')){
 console.log(JSON.stringify({target:targetName,compiler,sourceList},null,2));
 process.exit(0);
}
if(!toolRoot) throw Error('Set AC5_ROOT to a licensed ARMCC5 installation root (containing bin).');
const compilerExe=path.join(toolRoot,'bin',compiler==='GCC'?'arm-none-eabi-gcc.exe':'armcc.exe');
if(!fs.existsSync(compilerExe)) throw Error('Compiler not found: '+compilerExe);
const options=structuredClone(tc.options);
options.global.toolPrefix=compiler==='GCC'?'arm-none-eabi-':'';
options.global['arm-thumb-mode']='thumb';
options.global['microcontroller-cpu']='cortex-m3';
options.global['microcontroller-fpu']='cortex-m3';
options.global['microcontroller-float']='cortex-m3';
options.global['$arch-extensions']='';
options.global['$clang-arch-extensions']='';
options.global['$armlink-arch-extensions']='';
options.linker['link-scatter']=[path.join(root,tc.scatterFilePath).replaceAll('\\','/')];
options.linker['$toolName']=compiler==='GCC'?'gcc':'armlink';
const outDir=path.join('build',targetName);
fs.mkdirSync(path.join(root,outDir),{recursive:true});
const params={
 name:cfg.name,target:targetName,toolchain:compiler,toolchainLocation:toolRoot,
 toolchainCfgFile:path.join(extension,'res/data/models',compiler==='GCC'?'arm.gcc.model.json':'arm.v5.model.json'),
 buildMode:'fast|multhread',showRepathOnLog:true,threadNum:4,rootDir:root,
 dumpPath:outDir,outDir,incDirs:target.cppPreprocessAttrs.incList,libDirs:[],
 defines:target.cppPreprocessAttrs.defineList,sourceList,alwaysInBuildSources:[],sourceParams:{},options,
 env:{ProjectRoot:root,ProjectName:cfg.name,ConfigName:targetName,OutDir:path.join(root,outDir),
      OutDirRoot:'build',ExecutableName:path.join(root,outDir,cfg.name),ToolchainRoot:toolRoot,
      EIDE_MSYS:path.join(os.homedir(),'.eide/bin/builder/msys/bin')},
 sysPaths:[path.join(toolRoot,'bin')]
};
const file=path.join(root,outDir,'builder.params');
fs.writeFileSync(file,JSON.stringify(params,null,2));
const builder=process.env.EIDE_BUILDER||path.join(extension,'res/tools/win32/unify_builder/unify_builder.exe');
const args=['-p',file,'--no-color'];
if(process.argv.includes('--dry-run')) args.push('--dry-run');
if(process.argv.includes('--rebuild')) args.push('--rebuild');
const result=spawnSync(builder,args,{cwd:root,stdio:'inherit'});
if(result.error) throw result.error;
process.exitCode=result.status??1;
