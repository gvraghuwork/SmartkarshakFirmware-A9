<?php 
include('QRLibrary/qrlib.php');
	$CommandFolder = 'Commands\\';
	$DocRootPath = 'C:/xampp/htdocs/';
	$resdir = 'res/';
	$Dir = 'QRImages/';
	$LoaderDir = 'LoaderFiles/';
	$ConfigDir = 'ConfigFiles/';
	$LoaderDirDos = 'LoaderFiles\\';
	$ConfigDirDos = 'ConfigFiles\\';
	$QRImagesInd = $Dir.'Individual/';
	$QRImagesA4 = $Dir.'A4Sheets/';
	$QRImagesA3 = $Dir.'A3Sheets/';
	$StickerOrg = 'sticker_190315.jpg'; //File name of Original sticker file without QR Code
	
	//Create New Directories
	exec('mkdir ConfigFiles');
	exec('mkdir QRImages');
	exec('mkdir QRImages\Individual');
	exec('mkdir QRImages\A4Sheets');
	exec('mkdir QRImages\A3Sheets');
	exec('mkdir LoaderFiles');

	send_message("Please Wait while processing your request...\n");
	echo "<br>";
	$post = $_POST['qrText'];		//Read Post Data which is a JSON Object.
	$jsonArray = json_decode($post,true);
	$JsonObjCnt = count($jsonArray);
	$pageA4cnt = 0;		//This variable stores number of images in a A4 page which contains only QR Images in number of 3
	$pageA3cnt = 0;		//This variable stores number of images in a A3 page which contains Box Sticker along with QR code
	$pageA4Num = 0;		//This variable stores number of pages of A4 sheet
	$pageA3Num = 0;		//This variable stores number of pages of A3 sheet
	$marginA3_x = 0;
	$marginA3_y = 70;
	$stickergapA3_x = 0;
	$stickergapA3_y = 0;
	$marginA4_x = 350;
	$marginA4_y = 300;
	$stickergapA4_x = 110;
	$stickergapA4_y = 50;
	$stickersPerSheetA4 = 16;
	$stickersPerLineA3 = 6;
	$stickersPerSheetA3 = 30;
	for($stickercnt = 0;$stickercnt < $JsonObjCnt;$stickercnt++)
	{
		if($pageA3cnt == 0)
		{
			$imgA3Page = imagecreatetruecolor(7200,10800);	//Create a new A3 canvas
			$pagebackgroundA3 = imagecolorallocate( $imgA3Page, 255, 255, 255 );
			imagefill($imgA3Page,0,0,$pagebackgroundA3);
			$pageA3Num++;
		}
		if($pageA4cnt == 0)
		{
			$imgA4Page = imagecreatetruecolor(4980,7020);
			$pagebackgroundA4 = imagecolorallocate($imgA4Page,255,255,255);	
			imagefill($imgA4Page,0,0,$pagebackgroundA4);
			$pageA4Num++;
		}
		$QRFileName = $QRImagesInd.$jsonArray[$stickercnt]['SerialNum'].'.png';	
		QRcode::png(json_encode($jsonArray[$stickercnt]),$QRFileName,QR_ECLEVEL_H,10,1,false);	
		$QRImg = imagecreatefrompng($QRFileName);
		$stickerOriginal = $DocRootPath.$resdir.$StickerOrg;		//File name of Original sticker file without QR Code with path
		$imgStickerQR = imagecreatefromjpeg($stickerOriginal);		//File object for Sticker on which QR code is overlayed.
		
		//Merge QR Code with Sticker
		mergeQR1($imgStickerQR,$QRImg,$jsonArray[$stickercnt]['SerialNum'],25,620);
		
		//copy Sticker image onto canvas
		imagecopy($imgA3Page,$imgStickerQR,$marginA3_x+($pageA3cnt%$stickersPerLineA3)*(imagesx($imgStickerQR)+$stickergapA3_x),
					$marginA3_y+intval($pageA3cnt/$stickersPerLineA3)*(imagesy($imgStickerQR)+$stickergapA3_y),0,0,
					imagesx($imgStickerQR),imagesy($imgStickerQR));
					
		$ImgQRWithText = imagecreatetruecolor(600,700);
		//Copy QR code and Serial Number
		QRMergeText($ImgQRWithText,$QRImg,$jsonArray[$stickercnt]['SerialNum']);
		
		//copy three images onto A4 sheet
		for($NumOfCopy = 0;$NumOfCopy<3;$NumOfCopy++)
		{
		imagecopy($imgA4Page,$ImgQRWithText,$marginA4_x+($stickercnt%2)*(imagesx($ImgQRWithText)+$stickergapA4_x)*3+$NumOfCopy*(imagesx($ImgQRWithText)+$stickergapA4_x),
					$marginA4_y+intval(($stickercnt%$stickersPerSheetA4)/2)*(imagesy($ImgQRWithText)+$stickergapA4_y),0,0,
					imagesx($ImgQRWithText),imagesy($ImgQRWithText));
		}
		imagedestroy($imgStickerQR);
		imagedestroy($QRImg);
		imagedestroy($ImgQRWithText);
		if(++$pageA3cnt >= $stickersPerSheetA3)
		{
			echo '            .....Saving A3 Sheet Number '.$pageA3Num.' '.'<br>';
			$pageA3cnt = 0;
			imagejpeg($imgA3Page,$QRImagesA3.'A3StickerPage'.$pageA3Num.'.jpg');
			imagedestroy($imgA3Page);
		}
		if(++$pageA4cnt >=$stickersPerSheetA4)
		{
			echo '            .....Saving A4 Sheet Number '.$pageA4Num.' '.'<br>';
			$pageA4cnt = 0;
			imagejpeg($imgA4Page,$QRImagesA4.'A4QRCodes'.$pageA4Num.'.jpg');
			imagedestroy($imgA4Page);
		}
		send_message("\nRunning file ".$jsonArray[$stickercnt]['SerialNum']);
		//creating config files and loader files
		$configfile = $ConfigDir.$jsonArray[$stickercnt]['SerialNum'].'.cfg';
		file_put_contents($configfile,json_encode($jsonArray[$stickercnt]));
		$GenLoader = $CommandFolder.'LoaderGen.exe '.$configfile;
		exec($GenLoader);
		$MovLoaderfile = 'move '.$ConfigDirDos.$jsonArray[$stickercnt]['SerialNum'].'.lod '.$LoaderDirDos;
	//	echo $MovLoaderfile;
		exec($MovLoaderfile);
		echo "<br>";
	}
	if($pageA3cnt != 0)
	{
		echo '            .....Saving final A3 Sheet Number '.$pageA3Num.' '.'<br>';
		imagejpeg($imgA3Page,$QRImagesA3.'A3StickerPage'.$pageA3Num.'.jpg');
		imagedestroy($imgA3Page);
	}
	if($pageA4cnt != 0)
	{
		echo '            .....Saving final A4 Sheet Number '.$pageA4Num.' '.'<br>';
		imagejpeg($imgA4Page,$QRImagesA4.'A4QRCodes'.$pageA4Num.'.jpg');
		imagedestroy($imgA4Page);
	}
	echo '........................Compressing all Files'.'<br>';
	
	exec('delete QRfiles.zip');
	
	$compress = $CommandFolder.'zip.exe -r QRfiles.zip ConfigFiles QRImages LoaderFiles';
	exec($compress);
	echo '........................Removing Temporary Files'.'<br>';
	//Remove old Directories
	exec('rmdir /S /Q ConfigFiles');
	exec('rmdir /S /Q QRImages');
	exec('rmdir /S /Q LoaderFiles');
	
	echo "<br>"."<br>"."<br>"."...done..   :-)";

	$URL="QRCodeResult.html";
	echo "<script type='text/javascript'>document.location.href='{$URL}';</script>";
	echo '<meta http-equiv="refresh" content="0;url=' . $URL . '">';
	
	//Fucntion to Create a QR Image along with Serial Number at bottom
function QRMergeText($DstImg,$SrcImg,$SerialNum)
{
	$QR_Size = imagesx($DstImg);
	$TxtSize = 85;
	//$QRImgResize = imagecreatetruecolor($QR_Size,$QR_Size);
	$imageBgColor = imagecolorallocate($DstImg,255,255,255);
	imagefill($DstImg,0,0,$imageBgColor);
	imagecopyresized($DstImg,$SrcImg,0,0,0,0,$QR_Size,$QR_Size,imagesx($SrcImg),imagesy($SrcImg));	//Copy resized QR code to destination image exactly the size of the width.
	$imageText = imagecreatetruecolor(imagesy($DstImg),$TxtSize);
	$textBGcolor = imagecolorallocate($imageText,255,255,255);
	$textColor = imagecolorallocate($imageText,0,0,0);
	imagefill($imageText,0,0,$textBGcolor);
	imagettftext($imageText,$TxtSize-20,0,0,$TxtSize-10,$textColor,'impact.ttf',$SerialNum);
	imagecopy($DstImg,$imageText,30,$QR_Size+10,0,0,imagesx($imageText),imagesy($imageText));
	imagedestroy($imageText);
}


//This function copies QRImage at specified location and add serial number to the bottom of the image
function mergeQR1($DstImg,$SrcImg,$SerialNum,$Dst_x,$Dst_y)
{
	$txtSize = 45;
	$QR_Size = 575;
	$QRImgResize = imagecreatetruecolor($QR_Size,$QR_Size);
	imagecopyresized($QRImgResize,$SrcImg,0,0,0,0,$QR_Size,$QR_Size,imagesx($SrcImg),imagesy($SrcImg));	
	$imageText = imagecreatetruecolor(600,$txtSize);
	$text_color = imagecolorallocate( $imageText, 0, 0, 0 );
	$imageTxtBgColor=imagecolorallocate($imageText,255,255,255);
	imagefill($imageText,0,0,$imageTxtBgColor);
	imagettftext($imageText,$txtSize-5,0,0,$txtSize,$text_color,'l_10646.ttf',$SerialNum);
	imagecopy($DstImg,$QRImgResize,imagesx($DstImg)/2,25,0,0,$QR_Size,$QR_Size);
	imagecopyresized($DstImg,$imageText,320,imagesy($DstImg)-$txtSize-25,0,0,800,$txtSize,600,$txtSize);
	imagedestroy($imageText);
	imagedestroy($QRImgResize);
}
	//This function merges QR code onto the destination image at specificied location by centering the QR code horizontally.
function mergeQR($DstImg,$SrcImg,$SerialNum,$Dst_x,$Dst_y)
{
	$txtSize = 45;
	$QR_Size = imagesx($DstImg)-2*$Dst_x;		
	$QRImgResize = imagecreatetruecolor($QR_Size,$QR_Size);
	imagecopyresized($QRImgResize,$SrcImg,0,0,0,0,$QR_Size,$QR_Size,imagesx($SrcImg),imagesy($SrcImg));	
	$ColorDstWhite = imagecolorallocate($DstImg,255,255,255);
	$ColorDstBlack = imagecolorallocate($DstImg,0,0,0);
	$ColorSrcWhite = imagecolorallocate($QRImgResize,255,255,255);
	$ColorSrcBlack = imagecolorallocate($QRImgResize,0,0,0);
	$imageText = imagecreatetruecolor(600,$txtSize);
	$text_color = imagecolorallocate( $imageText, 0, 0, 0 );
	$imageTxtBgColor=imagecolorallocate($imageText,255,255,255);
	imagefill($imageText,0,0,$imageTxtBgColor);
	imagettftext($imageText,$txtSize-5,0,0,$txtSize,$text_color,'l_10646.ttf',$SerialNum);
	for($width = $Dst_x;$width < ($QR_Size+$Dst_x);$width++)
	{
		for($height = $Dst_y;$height < ($QR_Size+$Dst_y);$height++)
		{
			$DstPixColor = imagecolorat($DstImg,$width,$height);
			$SrcPixColor = imagecolorat($QRImgResize,$width-$Dst_x,$height-$Dst_y);
			if($DstPixColor == $ColorDstWhite)
			{
				if($SrcPixColor == $ColorSrcBlack)
					imagesetpixel($DstImg,$width,$height,$ColorDstBlack);
			}
			else
			{
				if($SrcPixColor == $ColorSrcWhite)
					imagesetpixel($DstImg,$width,$height,$ColorDstWhite);

			}
		}
	}
	imagecopyresized($DstImg,$imageText,320,imagesy($DstImg)-$txtSize-25,0,0,800,$txtSize,600,$txtSize);
	imagedestroy($imageText);
	imagedestroy($QRImgResize);

}

function send_message($message) {
   echo $message;
    echo PHP_EOL;
      
    ob_flush();
    flush();
	} 
?>