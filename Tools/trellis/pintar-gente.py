# python pintar-gente.py malha.ply saida.ply pasta : projeta frente.png, lado.png e costas.png numa pessoa em pé (frente em -Y, lado olhando
# para a direita), ponto a ponto. É a prova de cor, não a textura final. Roda com o Python do `amb` do TRELLIS.
import sys, os, numpy as np, trimesh, cv2
from PIL import Image
os.environ["U2NET_HOME"]="C:/Users/Felip/source/ferramentas/trellis/cache/u2net"
import rembg
from scipy.ndimage import map_coordinates
m=trimesh.load(sys.argv[1],process=True)
base=m.visual.vertex_colors[:,:3].astype(float)
v,f,at=trimesh.remesh.subdivide(m.vertices,m.faces,vertex_attributes={"c":base}); c0=at["c"]
m=trimesh.Trimesh(v,f,process=False); n=m.vertex_normals; v=np.asarray(m.vertices)
ses=rembg.new_session("u2net"); N=900; soma=np.zeros((len(v),3)); peso=np.zeros(len(v))
zmin,zmax=v[:,2].min(),v[:,2].max()
# vista: arquivo, eixo para a direita da foto, para quem olha a foto
for arq,dir_,olha,forca in (("frente",(1,0,0),(0,-1,0),1.0),("costas",(-1,0,0),(0,1,0),1.0),("lado",(0,-1,0),(-1,0,0),.8),("lado",(0,-1,0),(1,0,0),.8)):
    im=Image.open("%s/%s.png"%(sys.argv[3],arq)).convert("RGB"); a=np.array(rembg.remove(im,session=ses,only_mask=True)); rgb=np.array(im)
    dentro=(a>128).astype(np.uint8); dentro=(cv2.connectedComponentsWithStats(dentro)[1]==1+cv2.connectedComponentsWithStats(dentro)[2][1:,4].argmax()).astype(np.uint8)
    ys,xs=np.nonzero(dentro); cheio=cv2.erode(dentro,np.ones((5,5)))
    # além da beira, a cor de dentro mais perto
    d,l=cv2.distanceTransformWithLabels(1-cheio,cv2.DIST_L2,5,labelType=cv2.DIST_LABEL_PIXEL)
    py,px=np.nonzero(cheio); tab=np.zeros((l.max()+1,3)); tab[l[py,px]]=rgb[py,px]; rgb=tab[l].astype(np.float32)
    dir_,olha=np.array(dir_,float),np.array(olha,float); u=v@dir_
    X=xs.min()+(u-u.min())/np.ptp(u)*np.ptp(xs); Y=ys.max()-(v[:,2]-zmin)/(zmax-zmin)*np.ptp(ys)
    # quem está na frente
    prof=v@olha; ix=((u-u.min())*N).astype(int); iz=((v[:,2]-zmin)*N).astype(int); zb=np.full((ix.max()+1,iz.max()+1),-9.); np.maximum.at(zb,(ix,iz),prof); zb=cv2.dilate(zb.astype(np.float32),np.ones((3,3)))
    ve=prof>zb[ix,iz]-.02
    w=np.clip(n@olha-.15,0,1)**2*ve*forca
    cor=np.column_stack([map_coordinates(rgb[...,q],[Y,X],order=1,mode='nearest') for q in range(3)])
    soma+=cor*w[:,None]; peso+=w; print(arq,"proporção foto %.2f malha %.2f"%(np.ptp(xs)/np.ptp(ys),np.ptp(u)/(zmax-zmin)))
k=np.clip(peso/.05,0,1)[:,None]; c=np.where(peso[:,None]>0,soma/np.maximum(peso,1e-9)[:,None],0)*k+c0*(1-k)
trimesh.Trimesh(v,f,vertex_colors=np.column_stack([c,np.full(len(c),255)]).astype(np.uint8),process=False).export(sys.argv[2])
