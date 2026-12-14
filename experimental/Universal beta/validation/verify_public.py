#!/usr/bin/env python3
"""Offline resolver for this release's restricted include layout; NOT ESPHome schema validation."""
from pathlib import Path
import argparse,hashlib,json,re,sys,copy
import yaml
from jinja2 import Environment, StrictUndefined
ROOT=Path(__file__).resolve().parents[1]
MODELS={'itec':1,'eco':2,'split':4,'xt':8,'xtr':16,'atec':32}
PROFILES={'passive':0,'dcm_read_only':1,'write_user':2}
PINS={'uart_tx_pin':'GPIO17','uart_rx_pin':'GPIO18','rs485_de_pin':'GPIO21'}
EXTRA={'heatpump_model','firmware_profile',*PINS}
class Loader(yaml.CSafeLoader if hasattr(yaml,'CSafeLoader') else yaml.SafeLoader):pass
def mapping(loader,node,deep=False):
 out={}
 for k,v in node.value:
  key=loader.construct_object(k,deep=deep)
  if key in out:raise ValueError(f'duplicate key {key!r}')
  out[key]=loader.construct_object(v,deep=deep)
 return out
Loader.add_constructor(yaml.resolver.BaseResolver.DEFAULT_MAPPING_TAG,mapping)
Loader.add_multi_constructor('!',lambda l,t,n:{'tag':t,'value':l.construct_scalar(n)})
def load(p):return yaml.load(p.read_text(),Loader=Loader)
def sha(b):return hashlib.sha256(b).hexdigest()
def digest(d):return sha(json.dumps(d,sort_keys=True,ensure_ascii=False).encode())
def contained(p):
 p=p.resolve();assert p.is_relative_to(ROOT.resolve()),p
 return p

def assemble(model,profile,base=None):
 if model not in MODELS or profile not in PROFILES:raise ValueError('Unknown model/profile')
 root=load(ROOT/'thermia.yaml') if base is None else base
 assert set(root)=={'substitutions','packages'}
 assert root['packages']=={
  'thermia':{'tag':'include','value':'xtr_core/thermia_core.yaml'},
  'release_info':{'tag':'include','value':'packages/release_info.yaml'}
 }
 # Historical canonical digest reconstruction only; the active root selects xtr_core.
 root={**root, 'packages':{
  'thermia':{'tag':'include','value':'packages/profiles/${heatpump_model}/${firmware_profile}.yaml'},
  'release_info':{'tag':'include','value':'packages/release_info.yaml'},
  'oem_hours':{'tag':'include','value':"packages/oem_telemetry/${'hours_passive' if firmware_profile == 'passive' else 'hours_native'}.yaml"}
 }}
 p=contained(ROOT/'packages/profiles'/model/(profile+'.yaml'));selected=load(p)
 # Reconstruct the frozen 1.0 base digests for comparison only. Live XTR
 # native candidates below use two additional content-addressed modules.
 if model=='xtr' and profile in ('dcm_read_only','write_user'):
  old_uart={'dcm_read_only':'6700ca2f527cff6b3704','write_user':'43fd6a4d81be60ea45bc'}[profile]
  old_esp={'dcm_read_only':'1399c9aa975dc653ee07','write_user':'fb6c77fe92fe696042fd'}[profile]
  selected['uart']['value']='../../modules/uart/'+old_uart+'.yaml'
  selected['esphome']['value']='../../modules/esphome/'+old_esp+'.yaml'
  for i in range(4):selected['substitutions'].pop('thermia_native_dcm_key_'+str(i))
 out={};refs=[]
 for key,ref in selected.items():
  if key=='substitutions':
   assert isinstance(ref,dict) and list(ref)[:6]==['show_itec_1stgen','show_eco','show_split','show_xt','show_xtr','show_atec'];out[key]=ref;continue
  if ref is None:out[key]=None;continue
  assert ref['tag']=='include'
  path=contained(p.parent/ref['value']);assert path.parent==(ROOT/'packages/modules'/key).resolve()
  raw=path.read_bytes()
  # Keep the original module identifiers and canonical core digests stable.
  # Only the esphome header paths changed; hash the reverse-normalized bytes.
  if key=='esphome':
   raw=re.sub(rb'(?m)^- \.\./\.\./\.\./components/thermia_itec/',b'- components/thermia_itec/',raw)
  assert sha(raw)[:20]==path.stem,(key,path)
  out[key]=load(path);refs.append(str(path.relative_to(ROOT)))
  if key=='esphome':
   for h in out[key]['includes']:
    assert h.startswith('../../../components/thermia_itec/'),h
    assert contained(path.parent/h).is_file(),h
   # Compare the base configuration with its historical canonical digest.
   out[key]['includes']=[str(contained(path.parent/h).relative_to(ROOT)) for h in out[key]['includes']]
 # Exactly one selected profile; the root only adds/overrides substitutions.
 user={**root['substitutions'],'heatpump_model':model,'firmware_profile':profile}
 assert not any(k.startswith('cm930_') or k in ('show_itec_1stgen','show_eco','show_split','show_xt','show_xtr','show_atec') for k in user)
 out['substitutions']={**out['substitutions'],**user}
 def resolve(x):
  if isinstance(x,dict):return {k:resolve(v) for k,v in x.items()}
  if isinstance(x,list):return [resolve(v) for v in x]
  if isinstance(x,str):
   for k in PINS:
    if x=='${'+k+'}':return user[k]
  return x
 out=resolve(out)
 for k in EXTRA:out['substitutions'].pop(k,None)
 flags=['show_itec_1stgen','show_eco','show_split','show_xt','show_xtr','show_atec']
 assert sum(1<<i for i,k in enumerate(flags) if out['substitutions'][k] is True)==MODELS[model]
 assert f'-DTHERMIA_FIRMWARE_PROFILE={PROFILES[profile]}' in out['esphome']['build_flags']
 assert f'-DTHERMIA_COMPOSED_MODEL_MASK={MODELS[model]}' in out['esphome']['build_flags']
 for h in out['esphome']['includes']:assert contained(ROOT/h).is_file()
 # Pin substitution never adds TX to passive or alters DE polarity.
 assert out['uart']['rx_pin']['number']==user['uart_rx_pin']
 if profile=='passive':
  assert 'tx_pin' not in out['uart'] and 'switch' not in out and 'script' not in out
  assert out['output'][0]['pin']['number']==user['rs485_de_pin'] and out['output'][0]['pin']['inverted'] is False
  assert not out['api'].get('actions')
 else:
  assert out['uart']['tx_pin']['number']==user['uart_tx_pin']
  de=[e for e in out['switch'] if e.get('id')=='waveshare_rs485_direction'];assert len(de)==1 and de[0]['pin']['number']==user['rs485_de_pin']
  assert not out['api'].get('actions')
 return out,refs


HOUR_IDS={'cm930u_value_'+k for k in ('cooling_hours','aux1_hours','aux2_hours','aux3_hours','external_aux_hours')}
def check_additions(cfg,profile):
 release=load(ROOT/'packages/release_info.yaml')
 hours=load(ROOT/'packages/oem_telemetry'/('hours_passive.yaml' if profile=='passive' else 'hours_native.yaml'))
 assert set(release)=={'text_sensor'} and set(hours)=={'sensor'}
 assert len(release['text_sensor'])==1 and release['text_sensor'][0]['id']=='thermia_universal_distribution'
 assert 'Universal 1.4.0 Shared Provider Experimental / PUBLIC' in release['text_sensor'][0]['lambda']
 assert len(hours['sensor'])==5 and {e['id'] for e in hours['sensor']}==HOUR_IDS
 base_ids={e['id'] for group in cfg.values() if isinstance(group,list) for e in group if isinstance(e,dict) and 'id' in e}
 assert not (base_ids & (HOUR_IDS|{'thermia_universal_distribution'}))
 for e in hours['sensor']:
  assert e['disabled_by_default'] is True and e['unit_of_measurement']=='h' and e['state_class']=='total_increasing'
  assert e['platform']=='template' and 'number_if_changed' in e['lambda']
  assert ('monitor().value' in e['lambda']) if profile=='passive' else ('cm930u_cache' in e['lambda'])
 return release,hours

def normalized_core_source_id(path):
 # Reproduce Git's tree/object identity with only the source-id line normalized.
 # All tracked files under xtr_core are regular 100644 blobs.
 def obj(kind, raw):
  return hashlib.sha1(kind.encode()+b' '+str(len(raw)).encode()+b'\0'+raw).digest()
 def tree(directory):
  entries=[]
  for child in sorted(directory.iterdir(),key=lambda p:p.name+('/' if p.is_dir() else '')):
   assert not child.is_symlink(),child
   if child.is_dir():
    mode=b'40000'; ident=tree(child)
   else:
    mode=b'100644'; data=child.read_bytes()
    if child==path/'thermia_core.yaml':
     data,n=re.subn(rb'(?m)^  thermia_source_id: "[0-9a-f]{20}" report=json.loads((ROOT/'validation'/'PUBLIC_MANIFEST.json').read_text()); seen=set();refs=set()
 for row in report['profile_combinations']:
  m,p=row['model'],row['firmware_profile'];cfg,r=assemble(m,p);refs.update(r);seen.add((m,p))
  # ESPHome rejects an empty globals component after remote package merging.
  # Only the historical digest reconstruction retains that empty list.
  assert 'globals' not in cfg if p=='passive' else 'globals' in cfg
  canonical={**cfg,'globals':[]} if p=='passive' else cfg
  assert digest(canonical)==row['canonical_merged_sha256']
  check_additions(cfg,p)
  assert any(row['source_id'] in str(e.get('lambda','')) for e in cfg['text_sensor'])
  assert cfg['substitutions']['show_calendar_details'] is True
  assert not cfg['api'].get('actions')
  assert not any('cm930_private_' in k for k in cfg['substitutions'])
  print(m,p,'PASS')
 assert seen==set((m,p) for m in MODELS for p in PROFILES)
 # New XTR auth candidate, kept separate from historical base digests.
 extra={
  'packages/modules/uart/9bc7b78a69e4f3ba7712.yaml',
  'packages/modules/uart/5fb6413c073ed47e499c.yaml',
  'packages/modules/esphome/4864db01653749fc0cf7.yaml',
  'packages/modules/esphome/6b1ddad7e31a364da168.yaml',
 }
 assert refs=={str(f.relative_to(ROOT)) for f in (ROOT/'packages/modules').rglob('*.yaml')}-extra
 for profile,uart_name,esp_name in (('dcm_read_only','9bc7b78a69e4f3ba7712','4864db01653749fc0cf7'),('write_user','5fb6413c073ed47e499c','6b1ddad7e31a364da168')):
  p=ROOT/'packages/profiles/xtr'/(profile+'.yaml');cfg=load(p)
  for i in range(4):assert cfg['substitutions']['thermia_native_dcm_key_'+str(i)]=='0u'
  assert cfg['uart']['value']=='../../modules/uart/'+uart_name+'.yaml'
  assert cfg['esphome']['value']=='../../modules/esphome/'+esp_name+'.yaml'
  uart_path=ROOT/'packages/modules/uart'/(uart_name+'.yaml')
  esphome_path=ROOT/'packages/modules/esphome'/(esp_name+'.yaml')
  raw=uart_path.read_bytes();assert sha(raw)[:20]==uart_name
  raw_esp=esphome_path.read_bytes()
  raw_norm=raw_esp.replace(b'../../../components/thermia_itec/',b'components/thermia_itec/')
  assert sha(raw_norm)[:20]==esp_name
  c=load(uart_path)['debug']['after']['sequence'][0]['lambda']
  assert 'const uint32_t dcm_keys[4]' in c
  assert 'if(any_keys && !all_keys) return false;' in c
  assert 'if(all_keys)' in c and 'local_approval::encrypt' in c
  assert 'known_challenge[29]' in c and 'known_response[21]' in c
  assert 'std::equal(req.begin(),req.end(),known_challenge)' in c
  assert 'const uint16_t crc=crc16_modbus(out.data(),19u);' in c
  deps=load(esphome_path)['includes']
  assert '../../../components/thermia_itec/local_approval_provider.h' in deps
  assert (ROOT/'components/thermia_itec/local_approval_provider.h').is_file()
 print('XTR dynamic/static auth candidate SOURCE checks PASS (2 native profiles)')
 # Active shared core: six model-specific targets on ONE native engine.
 x=ROOT/'xtr_core'
 models={'itec':1,'eco':2,'split':4,'xt':8,'xtr':16,'atec':32}
 profs=('passive','dcm_read_only','write_user','service')
 core=load(x/'thermia_core.yaml')
 assert core['substitutions']['thermia_core_version']=='1.9.35-universal.3'
 assert core['substitutions']['thermia_source_id']=='dbccb53189d84b125628'
 assert all(core['substitutions']['thermia_native_dcm_key_'+str(i)]=='0u' for i in range(4))
 assert core['packages']['thermia']['value']=='packages/profiles/${heatpump_model}/${firmware_profile}.yaml'
 assert 'native_approval_keys' not in core['packages']
 assert normalized_core_source_id(x)==core['substitutions']['thermia_source_id']
 check_shared_provider(x,core,models,profs)
 assert len(list((x/'components/thermia_itec').glob('*.h')))>=77
 assert len(list((x/'packages').rglob('*.yaml')))>=200
 fields={'itec':'show_itec_1stgen','eco':'show_eco','split':'show_split','xt':'show_xt','xtr':'show_xtr','atec':'show_atec'}
 head={'itec':'model_targets_itec_1stgen.h','eco':'model_targets_eco.h','split':'model_targets_split.h','xt':'model_targets_xt.h','xtr':'model_targets_xtr.h','atec':'model_targets_atec.h'}
 total_modules=total_headers=0
 for model,mask in models.items():
  for profile in profs:
   name=model+'/'+profile
   path=x/'packages/profiles'/model/(profile+'.yaml')
   assert path.is_file(),name
   body=path.read_text()
   for k,field in fields.items():
    expected='true' if k==model else 'false'
    assert re.search(r'(?m)^  '+field+r': '+expected+r'$',body),(name,field)
   refs=re.findall(r'!include\s+(?:\{file:\s*)?(\.\./\.\./modules/[\w/.-]+\.yaml)',body)
   assert len(refs)==(15 if profile=='passive' else 22),(name,len(refs))
   for rel in refs:
    assert contained(path.parent/rel).is_file(),(name,rel)
   assert len([r for r in refs if '/uart/' in r])==1,name
   assert len([r for r in refs if '/esphome/' in r])==1,name
   uart=contained(path.parent/next(r for r in refs if '/uart/' in r))
   assert ('tx_pin:' in uart.read_text()) == (profile!='passive'),name
   if profile!='passive':
    assert uart.name=='89ae0a39a6bacaff69cd.yaml',name
   else:
    assert uart.name=='3668f2c590f89607edd8.yaml',name
   esp=contained(path.parent/next(r for r in refs if '/esphome/' in r))
   cfg=load(esp)
   assert '-DTHERMIA_COMPOSED_MODEL_MASK='+str(mask) in cfg['build_flags'],name
   assert '-DTHERMIA_FIRMWARE_PROFILE='+str(profs.index(profile)) in cfg['build_flags'],name
   assert any(head[model] in h for h in cfg['includes']),name
   for h in cfg['includes']:
    assert contained(esp.parent/h).is_file(),(name,h)
    total_headers+=1
   total_modules+=len(refs)
   assert not re.search(r'(?m)^  cm930_private_approval_(enabled|body):',body),name
 native=(x/'packages/modules/uart/89ae0a39a6bacaff69cd.yaml').read_text()
 assert 'known_challenge[29]' in native and 'known_response[21]' in native
 assert 'Recorded exact response only if no owner key was supplied' in native
 assert 'std::equal(req.begin(),req.end(),known_challenge)' in native
 print('Modern shared Core 1.9.35: 24/24 model/profile SOURCE graphs PASS;',total_modules,'modules;',total_headers,'headers')


 try:assemble('xtr','service')
 except ValueError:pass
 else:raise AssertionError('Service selector accepted')
 print(len(seen),'historical 1.1.0 profiles; new 24-profile graph checked; TARGET COMPILE NOT RUN')
if __name__=='__main__':main()
,b'  thermia_source_id: "00000000000000000000"',data)
     assert n==1,child
    ident=obj('blob',data)
   entries.append(mode+b' '+child.name.encode('utf-8')+b'\0'+ident)
  return obj('tree',b''.join(entries))
 return tree(path).hex()[:20]

def check_shared_provider(x, core, models, profs):
 # Exercise the actual shared substitution expression, not a second provider.
 selector=core['packages']['native_provider']
 env=Environment(variable_start_string='${',variable_end_string='}',undefined=StrictUndefined)
 assert selector['tag']=='include'
 select=env.from_string(selector['value'])
 supported=load(x/'packages/shared/native/provider_cm930.yaml')['substitutions']
 unavailable=load(x/'packages/shared/native/provider_unavailable.yaml')['substitutions']
 assert set(supported)==set(unavailable)=={'cm930_private_approval_enabled','cm930_private_approval_body'}
 assert supported['cm930_private_approval_body']=={'tag':'include','value':'xtr_approval_body.yaml'}
 assert (x/'packages/shared/native/xtr_approval_body.yaml').is_file()
 assert unavailable['cm930_private_approval_enabled']=='false'
 assert unavailable['cm930_private_approval_body']=='return false;'
 gate=env.from_string(supported['cm930_private_approval_enabled'])
 cases=0
 for model in models:
  for profile in profs:
   selected=select.render(heatpump_model=model,firmware_profile=profile)
   assert contained(x/selected).is_file(),(model,profile,selected)
   if profile=='passive':
    assert selected=='packages/oem_telemetry/disabled.yaml'
   elif model=='atec':
    assert selected=='packages/shared/native/provider_unavailable.yaml'
   else:
    assert selected=='packages/shared/native/provider_cm930.yaml'
    for supplied in (0,1,2,3,4):
     for trial in (False,True):
      context=dict(heatpump_model=model,firmware_profile=profile,thermia_non_xtr_provider_experiment=trial)
      # Synthetic non-secret substitution tokens: this checks availability policy only.
      context.update({'thermia_native_dcm_key_'+str(i):('1u' if i<supplied else '0u') for i in range(4)})
      expected=supplied==4 and (model=='xtr' or (profile=='dcm_read_only' and trial))
      assert gate.render(**context)==str(expected).lower(),(model,profile,supplied,trial)
      cases+=1
 print('Shared provider selection: 24/24 source profiles; existing approval eligibility:',cases,'cases; no authentication or TX tested')

def main():
 report=json.loads((ROOT/'validation'/'PUBLIC_MANIFEST.json').read_text()); seen=set();refs=set()
 for row in report['profile_combinations']:
  m,p=row['model'],row['firmware_profile'];cfg,r=assemble(m,p);refs.update(r);seen.add((m,p))
  # ESPHome rejects an empty globals component after remote package merging.
  # Only the historical digest reconstruction retains that empty list.
  assert 'globals' not in cfg if p=='passive' else 'globals' in cfg
  canonical={**cfg,'globals':[]} if p=='passive' else cfg
  assert digest(canonical)==row['canonical_merged_sha256']
  check_additions(cfg,p)
  assert any(row['source_id'] in str(e.get('lambda','')) for e in cfg['text_sensor'])
  assert cfg['substitutions']['show_calendar_details'] is True
  assert not cfg['api'].get('actions')
  assert not any('cm930_private_' in k for k in cfg['substitutions'])
  print(m,p,'PASS')
 assert seen==set((m,p) for m in MODELS for p in PROFILES)
 # New XTR auth candidate, kept separate from historical base digests.
 extra={
  'packages/modules/uart/9bc7b78a69e4f3ba7712.yaml',
  'packages/modules/uart/5fb6413c073ed47e499c.yaml',
  'packages/modules/esphome/4864db01653749fc0cf7.yaml',
  'packages/modules/esphome/6b1ddad7e31a364da168.yaml',
 }
 assert refs=={str(f.relative_to(ROOT)) for f in (ROOT/'packages/modules').rglob('*.yaml')}-extra
 for profile,uart_name,esp_name in (('dcm_read_only','9bc7b78a69e4f3ba7712','4864db01653749fc0cf7'),('write_user','5fb6413c073ed47e499c','6b1ddad7e31a364da168')):
  p=ROOT/'packages/profiles/xtr'/(profile+'.yaml');cfg=load(p)
  for i in range(4):assert cfg['substitutions']['thermia_native_dcm_key_'+str(i)]=='0u'
  assert cfg['uart']['value']=='../../modules/uart/'+uart_name+'.yaml'
  assert cfg['esphome']['value']=='../../modules/esphome/'+esp_name+'.yaml'
  uart_path=ROOT/'packages/modules/uart'/(uart_name+'.yaml')
  esphome_path=ROOT/'packages/modules/esphome'/(esp_name+'.yaml')
  raw=uart_path.read_bytes();assert sha(raw)[:20]==uart_name
  raw_esp=esphome_path.read_bytes()
  raw_norm=raw_esp.replace(b'../../../components/thermia_itec/',b'components/thermia_itec/')
  assert sha(raw_norm)[:20]==esp_name
  c=load(uart_path)['debug']['after']['sequence'][0]['lambda']
  assert 'const uint32_t dcm_keys[4]' in c
  assert 'if(any_keys && !all_keys) return false;' in c
  assert 'if(all_keys)' in c and 'local_approval::encrypt' in c
  assert 'known_challenge[29]' in c and 'known_response[21]' in c
  assert 'std::equal(req.begin(),req.end(),known_challenge)' in c
  assert 'const uint16_t crc=crc16_modbus(out.data(),19u);' in c
  deps=load(esphome_path)['includes']
  assert '../../../components/thermia_itec/local_approval_provider.h' in deps
  assert (ROOT/'components/thermia_itec/local_approval_provider.h').is_file()
 print('XTR dynamic/static auth candidate SOURCE checks PASS (2 native profiles)')
 # Active shared core: six model-specific targets on ONE native engine.
 x=ROOT/'xtr_core'
 models={'itec':1,'eco':2,'split':4,'xt':8,'xtr':16,'atec':32}
 profs=('passive','dcm_read_only','write_user','service')
 core=load(x/'thermia_core.yaml')
 assert core['substitutions']['thermia_core_version']=='1.9.35-universal.3'
 assert core['substitutions']['thermia_source_id']=='dbccb53189d84b125628'
 assert all(core['substitutions']['thermia_native_dcm_key_'+str(i)]=='0u' for i in range(4))
 assert core['packages']['thermia']['value']=='packages/profiles/${heatpump_model}/${firmware_profile}.yaml'
 assert 'native_approval_keys' not in core['packages']
 assert len(list((x/'components/thermia_itec').glob('*.h')))>=77
 assert len(list((x/'packages').rglob('*.yaml')))>=200
 fields={'itec':'show_itec_1stgen','eco':'show_eco','split':'show_split','xt':'show_xt','xtr':'show_xtr','atec':'show_atec'}
 head={'itec':'model_targets_itec_1stgen.h','eco':'model_targets_eco.h','split':'model_targets_split.h','xt':'model_targets_xt.h','xtr':'model_targets_xtr.h','atec':'model_targets_atec.h'}
 total_modules=total_headers=0
 for model,mask in models.items():
  for profile in profs:
   name=model+'/'+profile
   path=x/'packages/profiles'/model/(profile+'.yaml')
   assert path.is_file(),name
   body=path.read_text()
   for k,field in fields.items():
    expected='true' if k==model else 'false'
    assert re.search(r'(?m)^  '+field+r': '+expected+r'$',body),(name,field)
   refs=re.findall(r'!include\s+(?:\{file:\s*)?(\.\./\.\./modules/[\w/.-]+\.yaml)',body)
   assert len(refs)==(15 if profile=='passive' else 22),(name,len(refs))
   for rel in refs:
    assert contained(path.parent/rel).is_file(),(name,rel)
   assert len([r for r in refs if '/uart/' in r])==1,name
   assert len([r for r in refs if '/esphome/' in r])==1,name
   uart=contained(path.parent/next(r for r in refs if '/uart/' in r))
   assert ('tx_pin:' in uart.read_text()) == (profile!='passive'),name
   if profile!='passive':
    assert uart.name=='89ae0a39a6bacaff69cd.yaml',name
   else:
    assert uart.name=='3668f2c590f89607edd8.yaml',name
   esp=contained(path.parent/next(r for r in refs if '/esphome/' in r))
   cfg=load(esp)
   assert '-DTHERMIA_COMPOSED_MODEL_MASK='+str(mask) in cfg['build_flags'],name
   assert '-DTHERMIA_FIRMWARE_PROFILE='+str(profs.index(profile)) in cfg['build_flags'],name
   assert any(head[model] in h for h in cfg['includes']),name
   for h in cfg['includes']:
    assert contained(esp.parent/h).is_file(),(name,h)
    total_headers+=1
   total_modules+=len(refs)
   if profile=='dcm_read_only' and model in ('itec','eco','split','xt'):
    assert 'thermia_non_xtr_provider_experiment' in body,name
    assert all(('thermia_native_dcm_key_'+str(i)) in body for i in range(4)),name
   if profile=='dcm_read_only' and model=='atec':
    assert "cm930_private_approval_enabled: 'false'" in body,name
 native=(x/'packages/modules/uart/89ae0a39a6bacaff69cd.yaml').read_text()
 assert 'known_challenge[29]' in native and 'known_response[21]' in native
 assert 'Recorded exact response only if no owner key was supplied' in native
 assert 'std::equal(req.begin(),req.end(),known_challenge)' in native
 print('Modern shared Core 1.9.35: 24/24 model/profile SOURCE graphs PASS;',total_modules,'modules;',total_headers,'headers')


 try:assemble('xtr','service')
 except ValueError:pass
 else:raise AssertionError('Service selector accepted')
 print(len(seen),'historical 1.1.0 profiles; new 24-profile graph checked; TARGET COMPILE NOT RUN')
if __name__=='__main__':main()
