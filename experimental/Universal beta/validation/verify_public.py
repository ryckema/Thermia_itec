#!/usr/bin/env python3
"""Offline resolver for this release's restricted include layout; NOT ESPHome schema validation."""
from pathlib import Path
import argparse,hashlib,json,re,sys,copy
import yaml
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
 assert root['packages']=={'thermia':{'tag':'include','value':'packages/profiles/${heatpump_model}/${firmware_profile}.yaml'}}
 p=contained(ROOT/'packages/profiles'/model/(profile+'.yaml'));selected=load(p)
 out={};refs=[]
 for key,ref in selected.items():
  if key=='substitutions':
   assert isinstance(ref,dict) and list(ref)[:6]==['show_itec_1stgen','show_eco','show_split','show_xt','show_xtr','show_atec'];out[key]=ref;continue
  if ref is None:out[key]=None;continue
  assert ref['tag']=='include'
  path=contained(p.parent/ref['value']);assert path.parent==(ROOT/'packages/modules'/key).resolve()
  assert sha(path.read_bytes())[:20]==path.stem,(key,path)
  out[key]=load(path);refs.append(str(path.relative_to(ROOT)))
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


def main():
 report=json.loads((ROOT/'validation'/'PUBLIC_MANIFEST.json').read_text()); seen=set();refs=set()
 for row in report['profile_combinations']:
  m,p=row['model'],row['firmware_profile'];cfg,r=assemble(m,p);refs.update(r);seen.add((m,p))
  assert digest(cfg)==row['canonical_merged_sha256']
  assert any(row['source_id'] in str(e.get('lambda','')) for e in cfg['text_sensor'])
  assert cfg['substitutions']['show_calendar_details'] is True
  assert not cfg['api'].get('actions')
  assert not any('cm930_private_' in k for k in cfg['substitutions'])
  print(m,p,'PASS')
 assert seen==set((m,p) for m in MODELS for p in PROFILES)
 assert refs=={str(f.relative_to(ROOT)) for f in (ROOT/'packages/modules').rglob('*.yaml')}
 try:assemble('xtr','service')
 except ValueError:pass
 else:raise AssertionError('Service selector accepted')
 print(len(seen),'profiles; Service rejected; all modules accounted for')
if __name__=='__main__':main()
